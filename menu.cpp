#include "menu.hpp"

#include "armorSkills/armor_set.hpp"
#include "armorSkills/armor_skills_list.hpp"
#include "buddies/buddies.hpp"
#include "characters/midori/midori.hpp"
#include "characters/pyro/pyro.hpp"
#include "characters/mc_bow/mc_bow.hpp"
#include "characters/mc_ls/mc_ls.hpp"
#include "helpers/damage.hpp"
#include "helpers/skill.hpp"
#include "helpers/stats.hpp"
#include "helpers/stats_file.hpp"
#include "visages/visage.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace
{
  //! Stats has no physical crit damage yet -> only the base +25% applies
  constexpr double PHYS_CRIT_DMG_PCT = 0.0;

  // ---------- Data ----------

  struct Character
  {
    std::string name;
    const std::vector<Skill> &(*skills)();
    const std::vector<Visage> &(*visages)(); //* the only visages this character can choose and compare
    const std::vector<ArmorSet> &(*armor_sets)(); //* the armor sets this character can preload
    float (*corePassive)(const Stats &); //* dmg% bonus from the character's core passive
    double elemental_specialization;     //* multiplier to the total damage of every attack (1.0 = none)
    double skill_boost_pct;              //* dmg% for SkillType::Skill moves (Skill Boost engraving)
    double ultimate_bonus_pct;           //* dmg% for SkillType::Ultimate moves (ultimate engraving)
    bool uses_spirit_gauge;              //* weapon modifier from the Spirit Gauge level
    double gauge_drop_bonus_pct;         //* Midori only: global multiplier % per stack, gained each time the gauge drops
    int gauge_drop_max_stacks;           //* Midori only (0 = the character doesn't have it)

    bool hasGaugeDrop() const { return gauge_drop_max_stacks > 0; }

    //* Engraving dmg% that applies to this kind of move
    double moveBonus(SkillType type) const
    {
      if (type == SkillType::Skill)
        return skill_boost_pct;
      if (type == SkillType::Ultimate)
        return ultimate_bonus_pct;
      return 0.0;
    }
  };

  //! Add new characters here
  const std::vector<Character> CHARACTERS = {
    {Midori::NAME, &Midori::skills, &Midori::visages, &Midori::armorSets, [](const Stats &s) { return Midori(s).getCorePassive(); },
     Midori::ELEMENTAL_SPECIALIZATION, Midori::SKILL_BOOST_PCT, Midori::ULTIMATE_BONUS_PCT,
     Midori::USES_SPIRIT_GAUGE, Midori::GAUGE_DROP_BONUS_PCT, Midori::GAUGE_DROP_MAX_STACKS},
    {Mc_bow::NAME, &Mc_bow::skills, &Mc_bow::visages, &Mc_bow::armorSets, [](const Stats &s) { return Mc_bow(s).getCorePassive(); },
     Mc_bow::ELEMENTAL_SPECIALIZATION, Mc_bow::SKILL_BOOST_PCT, Mc_bow::ULTIMATE_BONUS_PCT,
     Mc_bow::USES_SPIRIT_GAUGE, 0.0, 0},
    {Mc_ls::NAME, &Mc_ls::skills, &Mc_ls::visages, &Mc_ls::armorSets, [](const Stats &s) { return Mc_ls(s).getCorePassive(); },
     Mc_ls::ELEMENTAL_SPECIALIZATION, Mc_ls::SKILL_BOOST_PCT, Mc_ls::ULTIMATE_BONUS_PCT,
     Mc_ls::USES_SPIRIT_GAUGE, 0.0, 0},
    {Pyro::NAME, &Pyro::skills, &Pyro::visages, &Pyro::armorSets, [](const Stats &s) { return Pyro(s).getCorePassive(); },
     Pyro::ELEMENTAL_SPECIALIZATION, Pyro::SKILL_BOOST_PCT, Pyro::ULTIMATE_BONUS_PCT,
     Pyro::USES_SPIRIT_GAUGE, 0.0, 0},
  };

  //* Chosen buddy and tier (no buddy = every buff 0)
  struct BuddyChoice
  {
    const Buddy *buddy = nullptr;
    int tier = 1;

    BuddyTier buffs() const { return buddy ? buddy->tier(tier) : BuddyTier{}; }
  };

  //* One chosen armor skill and its level (level 0 = not active, never stored)
  struct ArmorChoice
  {
    const ArmorSkill *skill;
    int level;
  };

  //* Chosen armor skills (only the ones with level > 0)
  struct ArmorSetup
  {
    std::vector<ArmorChoice> skills;

    //* Total dmg% (physical + elemental bucket) from the active armor skills
    double dmgPct() const
    {
      double sum = 0.0;
      for (const ArmorChoice &a : skills)
        sum += a.skill->getDmgPct(a.level);
      return sum;
    }

    //* Total elemental dmg% (elemental only) from the active armor skills
    double elemPct() const
    {
      double sum = 0.0;
      for (const ArmorChoice &a : skills)
        sum += a.skill->getElemDmgPct(a.level);
      return sum;
    }
  };

  //* Used when no visage is chosen (every buff 0)
  const Visage NO_VISAGE("None", 0);

  //* One attack's damage as a normal hit, as a crit, and averaged by affinity
  struct Damage
  {
    double normal = 0.0;
    double crit = 0.0;
    double avg = 0.0;

    Damage &operator+=(const Damage &o)
    {
      normal += o.normal;
      crit += o.crit;
      avg += o.avg;
      return *this;
    }
  };

  //* Spirit Gauge level (0 none, 1 white, 2 yellow, 3 red) and Midori's gauge drop stacks
  //* A drop starts as pending: the next hit that deals damage activates it (without benefiting),
  //* and only the hits after that one get the stack
  struct GaugeState
  {
    int level = 0;
    int stacks = 0;  //* active stacks, these boost the damage
    int pending = 0; //* drops waiting for a damaging hit to activate them
  };

  const char *gaugeName(int level)
  {
    static const char *names[] = {"none", "white", "yellow", "red"};
    return names[std::clamp(level, 0, mhoMath::SPIRIT_GAUGE_MAX)];
  }

  struct Hit
  {
    std::string skill;
    std::string attack;
    float mv;
    SkillType type;
    GaugeState gauge; //* gauge when this hit landed (before its own change)
    Damage dmg;
  };

  struct Combo
  {
    std::string name;
    std::string character;
    Stats stats;
    BuddyChoice buddy;
    const Visage *visage;
    mhoMath::Hzv hzv;
    std::vector<Hit> hits;
    ArmorSetup armor;

    Damage total() const
    {
      Damage sum;
      for (const Hit &h : hits)
        sum += h.dmg;
      return sum;
    }
  };

  // ---------- Input helpers ----------

  std::string trim(const std::string &s)
  {
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos)
      return "";
    const auto e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
  }

  std::string readLine(const std::string &prompt)
  {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
    {
      std::cout << "\nInput closed, exiting.\n";
      std::exit(0);
    }
    return trim(line);
  }

  //* Reads a number in [min, max]. If `current` is given, Enter keeps it
  template <typename T>
  T readNumber(const std::string &label, std::optional<T> current = std::nullopt,
               T min = std::numeric_limits<T>::lowest(), T max = std::numeric_limits<T>::max())
  {
    while (true)
    {
      std::ostringstream prompt;
      prompt << "  " << label;
      if (current)
        prompt << " [" << *current << "]";
      prompt << ": ";

      const std::string line = readLine(prompt.str());
      if (line.empty() && current)
        return *current;

      std::istringstream in(line);
      T value;
      char extra;
      if (in >> value && !(in >> extra) && value >= min && value <= max)
        return value;

      std::cout << "  Invalid value, try again.\n";
    }
  }

  //* Reads a menu option: a number in [1, count] or one of the letters in `letters`
  //* Returns the number, or the (uppercase) letter as a negative char code
  int readOption(int count, const std::string &letters)
  {
    while (true)
    {
      const std::string line = readLine("> ");

      if (line.size() == 1 && std::isalpha(static_cast<unsigned char>(line[0])))
      {
        const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(line[0])));
        if (letters.find(c) != std::string::npos)
          return -c;
      }
      else
      {
        std::istringstream in(line);
        int n;
        char extra;
        if (in >> n && !(in >> extra) && n >= 1 && n <= count)
          return n;
      }

      std::cout << "  Invalid option, try again.\n";
    }
  }

  // ---------- Output helpers ----------

  void title(const std::string &text)
  {
    std::cout << "\n========== " << text << " ==========\n";
  }

  void printStats(const Stats &s)
  {
    std::cout << "  AD " << s.getAd()
              << " | Elem AD " << s.getElemAd()
              << " | Aff " << s.getAff() << "%"
              << " | Elem crit dmg " << s.getElemCrit() << "%"
              << " | Elem dmg " << s.getElemPercentage() << "%"
              << " | Food " << s.getFoodDmgPercentage() << "%"
              << " | Apex " << s.getApxLevel() << "\n";
  }

  void printBuddy(const BuddyChoice &b)
  {
    if (!b.buddy)
    {
      std::cout << "  Buddy: none\n";
      return;
    }
    const BuddyTier t = b.buffs();
    std::cout << "  Buddy: " << b.buddy->getName() << " (tier " << b.tier << ")"
              << " | Dmg " << t.getDmgBuff() << "%"
              << " | Aff " << t.getAffBuff() << "%"
              << " | Elem dmg " << t.getElemDmgBuff() << "%"
              << " | Elem crit dmg " << t.getElemCritBuff() << "%"
              << " | Core " << t.getCorePassive() << "%\n";
  }

  void printVisage(const Visage &v)
  {
    if (&v == &NO_VISAGE)
    {
      std::cout << "  Visage: none\n";
      return;
    }
    std::cout << "  Visage: " << v.getName() << " (cost " << v.getCost() << ")"
              << " | Core elem " << v.getCoreElemBuff() << "%"
              << " | Core phys " << v.getCorePhyBuff() << "%"
              << " | Elem dmg " << v.getElemPctBuff() << "%"
              << " | Phys dmg " << v.getPhyPctBuff() << "%"
              << " | Aff " << v.getAffBuff() << "%\n";
    if (!v.getComment().empty())
      std::cout << "    Note: " << v.getComment() << "\n";
  }

  void printArmor(const ArmorSetup &a)
  {
    if (a.skills.empty())
    {
      std::cout << "  Armor skills: none\n";
      return;
    }
    std::cout << "  Armor skills: ";
    for (std::size_t i = 0; i < a.skills.size(); ++i)
    {
      const ArmorChoice &c = a.skills[i];
      std::cout << (i ? ", " : "") << c.skill->getName() << " Lv" << c.level;
    }
    std::cout << "\n    Total: dmg " << a.dmgPct() << "% | Elem dmg " << a.elemPct() << "%\n";
  }

  void printHzv(const mhoMath::Hzv &h)
  {
    std::cout << "  HZV weapon " << h.weapon << " | HZV elem " << h.elem << "\n";
  }

  //* Normal | Crit | Average columns (11 wide each)
  void printDamage(const Damage &d)
  {
    std::cout << std::right << std::setw(11) << d.normal << std::setw(11) << d.crit << std::setw(11) << d.avg;
  }

  void printDamageHeader()
  {
    std::cout << std::right << std::setw(11) << "Normal" << std::setw(11) << "Crit" << std::setw(11) << "Average";
  }

  void printHits(const std::vector<Hit> &hits, const Damage &total)
  {
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "  " << std::left
              << std::setw(4) << "#"
              << std::setw(20) << "Skill"
              << std::setw(36) << "Attack"
              << std::right << std::setw(8) << "MV %";
    printDamageHeader();
    std::cout << "\n  " << std::string(101, '-') << "\n";

    for (std::size_t i = 0; i < hits.size(); ++i)
    {
      const Hit &h = hits[i];
      std::cout << "  " << std::left
                << std::setw(4) << i + 1
                << std::setw(20) << h.skill
                << std::setw(36) << h.attack
                << std::right << std::setw(8) << h.mv;
      printDamage(h.dmg);
      std::cout << "\n";
    }

    std::cout << "  " << std::string(101, '-') << "\n";
    std::cout << "  " << std::left << std::setw(62) << "TOTAL";
    printDamage(total);
    std::cout << "\n" << std::defaultfloat << std::setprecision(6);
  }

  // ---------- Damage ----------

  //! Unconfirmed: we assume the buddy's aff, elem dmg and elem crit add straight to the character's
  //! stats, so they also count for things like the core passive (e.g. Midori's aff -> dmg conversion)
  Stats withBuddy(Stats s, const BuddyTier &b)
  {
    s.setAff(s.getAff() + b.getAffBuff());
    s.setElemPercentage(s.getElemPercentage() + b.getElemDmgBuff());
    s.setElemCrit(s.getElemCrit() + b.getElemCritBuff());
    return s;
  }

  //! Unconfirmed, same as buddies: the visage's aff and elem dmg add straight to the character's stats
  Stats withVisage(Stats s, const Visage &v)
  {
    s.setAff(s.getAff() + v.getAffBuff());
    s.setElemPercentage(s.getElemPercentage() + v.getElemPctBuff());
    return s;
  }

  //* Everything needed to compute a hit, with the buddy and visage already applied
  struct Calc
  {
    Stats stats; //* character stats + buddy + visage
    BuddyTier buddy;
    const Visage *visage;
    mhoMath::Hzv hzv;
    float core_passive;
    double elemental_specialization;
    const Character *character;
    ArmorSetup armor;
  };

  Calc makeCalc(const Character &character, const Stats &base_stats, const BuddyChoice &buddy,
                const Visage &visage, const mhoMath::Hzv &hzv, const ArmorSetup &armor)
  {
    Calc c{withVisage(withBuddy(base_stats, buddy.buffs()), visage), buddy.buffs(), &visage, hzv, 0.0f,
           character.elemental_specialization, &character, armor};
    c.core_passive = character.corePassive(c.stats); //* uses the stats with buddy + visage
    return c;
  }

  Damage attackDamage(const Calc &c, float mv, SkillType type, const GaugeState &g = {})
  {
    const Stats &s = c.stats;
    mhoMath::Buffs buffs;
    buffs.food_pct = s.getFoodDmgPercentage();
    buffs.apx_lvl = s.getApxLevel();
    buffs.core_passive_pct = c.core_passive;
    buffs.buddy_dmg_pct = c.buddy.getDmgBuff();
    buffs.buddy_core_pct = c.buddy.getCorePassive();
    buffs.visage_phy_pct = c.visage->getPhyPctBuff();
    buffs.visage_core_phy_pct = c.visage->getCorePhyBuff();
    buffs.visage_core_elem_pct = c.visage->getCoreElemBuff();
    buffs.move_bonus_pct = c.character->moveBonus(type);
    buffs.armor_dmg_pct = c.armor.dmgPct();
    buffs.armor_elem_pct = c.armor.elemPct();
    if (c.character->uses_spirit_gauge)
      buffs.gauge_stack_pct = c.character->gauge_drop_bonus_pct * g.stacks;
    const double weapon_mod = c.character->uses_spirit_gauge ? mhoMath::spirit_gauge_mult(g.level) : 1.0;
    const double global_mult = mhoMath::gauge_drop_mult(buffs.gauge_stack_pct);

    auto hit = [&](mhoMath::CritMode mode) {
      const double phys = mhoMath::physical_atk(s.getAd(), s.getAff(), buffs, PHYS_CRIT_DMG_PCT,
                                                c.hzv.weapon, mode);
      const double elem = mhoMath::elemental_atk(s.getElemAd(), s.getAff(), s.getElemPercentage(), buffs,
                                                 s.getElemCrit(), c.hzv.elem, mode);
      return mhoMath::skill_dmg(phys, elem, mv, c.elemental_specialization, weapon_mod, global_mult);
    };

    return {hit(mhoMath::CritMode::Normal), hit(mhoMath::CritMode::Crit), hit(mhoMath::CritMode::Average)};
  }

  // ---------- Steps ----------

  //* Returns the chosen character, or nullptr to go back
  const Character *chooseCharacter()
  {
    title("Choose a character");
    for (std::size_t i = 0; i < CHARACTERS.size(); ++i)
      std::cout << "  " << i + 1 << ") " << CHARACTERS[i].name << "\n";
    std::cout << "  B) Back\n";

    const int opt = readOption(static_cast<int>(CHARACTERS.size()), "B");
    if (opt < 0)
      return nullptr;
    return &CHARACTERS[opt - 1];
  }

  //* Asks every stat. If `current` is given, Enter keeps the previous value
  Stats fillStats(const std::string &character, const std::optional<Stats> &current = std::nullopt)
  {
    title(character + " - Stats");
    if (current)
      std::cout << "  (Press Enter to keep the value in [brackets])\n";

    auto cur = [&](auto getter) -> std::optional<decltype(((*current).*getter)())> {
      if (current)
        return ((*current).*getter)();
      return std::nullopt;
    };

    Stats s;
    s.setAd(readNumber<int>("Attack (AD)", cur(&Stats::getAd), 0));
    s.setElemAd(readNumber<int>("Elemental attack", cur(&Stats::getElemAd), 0));
    s.setAff(readNumber<float>("Affinity % (25 = 25%)", cur(&Stats::getAff), -100.0f, 100.0f));
    s.setElemCrit(readNumber<float>("Elemental crit damage % (0 = only base +25%)", cur(&Stats::getElemCrit), 0.0f));
    s.setElemPercentage(readNumber<float>("Elemental damage %", cur(&Stats::getElemPercentage)));
    s.setFoodDmgPercentage(readNumber<int>("Food damage %", cur(&Stats::getFoodDmgPercentage), 0));
    s.setApxLevel(readNumber<int>("Apex level", cur(&Stats::getApxLevel), 0));
    return s;
  }

  //* Load stats from a file in stats/ or type them by hand
  //* If there are no stat files, goes straight to typing them
  Stats getStats(const std::string &character, const std::optional<Stats> &current = std::nullopt)
  {
    while (true)
    {
      const std::vector<std::string> files = statsFile::list();
      if (files.empty())
        return fillStats(character, current);

      title(character + " - Stats");
      std::cout << "  Load from " << statsFile::DIR << "/:\n";
      for (std::size_t i = 0; i < files.size(); ++i)
        std::cout << "  " << i + 1 << ") " << files[i].substr(statsFile::DIR.size() + 1) << "\n";
      std::cout << "  M) Type them by hand\n";

      const int opt = readOption(static_cast<int>(files.size()), "M");
      if (opt < 0)
        return fillStats(character, current);

      std::string error;
      if (std::optional<Stats> loaded = statsFile::load(files[opt - 1], error))
      {
        std::cout << "  Loaded " << files[opt - 1] << ":\n";
        printStats(*loaded);
        return *loaded;
      }
      std::cout << "  Couldn't load it: " << error << "\n";
    }
  }

  //* Lets the user pick a buddy (or none) and its tier
  BuddyChoice chooseBuddy()
  {
    title("Choose a buddy");
    for (std::size_t i = 0; i < buddies::ALL.size(); ++i)
      std::cout << "  " << i + 1 << ") " << buddies::ALL[i].getName() << "\n";
    std::cout << "  N) No buddy\n";

    const int opt = readOption(static_cast<int>(buddies::ALL.size()), "N");
    if (opt < 0)
      return {};

    BuddyChoice b;
    b.buddy = &buddies::ALL[opt - 1];
    b.tier = readNumber<int>("Tier (1 to 3)", std::nullopt, 1, Buddy::TIERS);
    return b;
  }

  //* Lets the user pick one of the character's visages (or none)
  const Visage &chooseVisage(const Character &character)
  {
    const std::vector<Visage> &list = character.visages();
    title(character.name + " - Choose a visage");
    for (std::size_t i = 0; i < list.size(); ++i)
    {
      std::cout << "  " << i + 1 << ") " << list[i].getName() << " (cost " << list[i].getCost() << ")\n";
      if (!list[i].getComment().empty())
        std::cout << "       Note: " << list[i].getComment() << "\n";
    }
    std::cout << "  N) No visage\n";

    const int opt = readOption(static_cast<int>(list.size()), "N");
    if (opt < 0)
      return NO_VISAGE;
    return list[opt - 1];
  }

  //* Sets every level from a preset (replaces what was chosen). Skills the list doesn't know are reported and skipped
  void applyArmorSet(const ArmorSet &set, std::vector<int> &levels)
  {
    std::fill(levels.begin(), levels.end(), 0);
    for (const ArmorSetEntry &e : set.getEntries())
    {
      const ArmorSkill *skill = armor_skills::find(e.skill);
      if (!skill)
      {
        std::cout << "  Unknown armor skill \"" << e.skill << "\" in \"" << set.getName() << "\", skipped.\n";
        continue;
      }
      levels[skill - &armor_skills::ALL[0]] = std::clamp(e.level, 0, skill->maxLevel());
    }
  }

  //* Lets the user pick one of the character's armor sets. Returns nullptr to go back
  const ArmorSet *chooseArmorSet(const Character &character)
  {
    const std::vector<ArmorSet> &sets = character.armor_sets();
    title(character.name + " - Armor presets");
    for (std::size_t i = 0; i < sets.size(); ++i)
    {
      std::cout << "  " << i + 1 << ") " << sets[i].getName() << "\n       ";
      const auto &entries = sets[i].getEntries();
      for (std::size_t j = 0; j < entries.size(); ++j)
        std::cout << (j ? ", " : "") << entries[j].skill << " Lv" << entries[j].level;
      std::cout << "\n";
      if (!sets[i].getComment().empty())
        std::cout << "       Note: " << sets[i].getComment() << "\n";
    }
    std::cout << "  B) Back\n";

    const int opt = readOption(static_cast<int>(sets.size()), "B");
    return opt < 0 ? nullptr : &sets[opt - 1];
  }

  //* Lets the user set the level of each armor skill (0 = not active), or load one of the character's presets first
  //* `current` is the previous setup, so changing it keeps what was already chosen
  ArmorSetup chooseArmor(const Character &character, const ArmorSetup &current = {})
  {
    const std::vector<ArmorSkill> &list = armor_skills::ALL;

    std::vector<int> levels(list.size(), 0);
    for (const ArmorChoice &c : current.skills)
      levels[c.skill - &list[0]] = c.level;

    while (true)
    {
      title("Armor skills");
      for (std::size_t i = 0; i < list.size(); ++i)
      {
        const ArmorSkill &s = list[i];
        std::cout << "  " << i + 1 << ") " << std::left << std::setw(34) << s.getName() << std::right
                  << " Lv " << levels[i] << "/" << s.maxLevel()
                  << " | dmg " << s.getDmgPct(levels[i]) << "% | elem dmg " << s.getElemDmgPct(levels[i]) << "%\n";
        if (!s.getComment().empty())
          std::cout << "       Note: " << s.getComment() << "\n";
      }
      const bool has_sets = !character.armor_sets().empty();
      if (has_sets)
        std::cout << "  S) Load a preset (replaces the levels above)\n";
      std::cout << "  C) Clear all\n"
                << "  D) Done\n";

      const int opt = readOption(static_cast<int>(list.size()), has_sets ? "SCD" : "CD");
      if (opt == -'D')
        break;
      else if (opt == -'C')
        std::fill(levels.begin(), levels.end(), 0);
      else if (opt == -'S')
      {
        if (const ArmorSet *set = chooseArmorSet(character))
          applyArmorSet(*set, levels);
      }
      else
        levels[opt - 1] = readNumber<int>(list[opt - 1].getName() + " level (0 = off)", levels[opt - 1], 0,
                                         list[opt - 1].maxLevel());
    }

    ArmorSetup setup;
    for (std::size_t i = 0; i < list.size(); ++i)
      if (levels[i] > 0)
        setup.skills.push_back({&list[i], levels[i]});
    return setup;
  }

  //* Asks both hitzone values. Enter keeps the value in [brackets] (100 = 1:1)
  mhoMath::Hzv fillHzv(const mhoMath::Hzv &current = {})
  {
    title("Hitzone values (HZV)");
    std::cout << "  (Press Enter to keep the value in [brackets], 100 = 1:1)\n";

    mhoMath::Hzv h;
    h.weapon = readNumber<int>("HZV weapon (physical)", current.weapon, 0);
    h.elem = readNumber<int>("HZV element", current.elem, 0);
    return h;
  }

  //* Lets the user pick attacks one by one. Returns nothing if cancelled
  //* Every attack of every skill is listed (grouped by skill) and picked by its number
  std::optional<std::vector<Hit>> buildCombo(const Character &character, const Stats &base_stats,
                                             const BuddyChoice &buddy, const Visage &visage,
                                             const mhoMath::Hzv &hzv, const ArmorSetup &armor)
  {
    const std::vector<Skill> &skills = character.skills();
    const Calc calc = makeCalc(character, base_stats, buddy, visage, hzv, armor);
    const float core_passive = calc.core_passive;

    //* Flat list: option number -> (skill, attack)
    struct Option
    {
      const Skill *skill;
      const Attack *attack;
    };
    std::vector<Option> options;
    for (const Skill &skill : skills)
      for (const Attack &attack : skill.getSkills())
        options.push_back({&skill, &attack});

    std::vector<Hit> hits;
    GaugeState gauge; //* current Spirit Gauge, changed by each hit

    //* What an attack does to the gauge after it hits
    //* 1) If it dealt damage, it activates the pending drops (they boost the hits after this one)
    //* 2) Then its own gauge change: a drop becomes a new pending stack
    auto applyGauge = [&](Gauge change, bool dealt_damage) {
      if (!character.uses_spirit_gauge)
        return;
      if (dealt_damage)
      {
        gauge.stacks = std::min(gauge.stacks + gauge.pending, character.gauge_drop_max_stacks);
        gauge.pending = 0;
      }
      if (change == Gauge::Up)
        gauge.level = std::min(gauge.level + 1, mhoMath::SPIRIT_GAUGE_MAX);
      else if (change == Gauge::Down && gauge.level > 0)
      {
        --gauge.level;
        if (character.hasGaugeDrop())
          gauge.pending = std::min(gauge.pending + 1, character.gauge_drop_max_stacks);
      }
    };

    while (true)
    {
      Damage total;
      for (const Hit &h : hits)
        total += h.dmg;

      title(character.name + " - Build combo");
      printBuddy(buddy);
      printVisage(visage);
      printArmor(armor);
      std::cout << "  Core passive: +" << core_passive << "% dmg"
                << " | Elemental specialization: x" << calc.elemental_specialization << "\n"
                << "  Skill Boost: +" << character.skill_boost_pct << "% (skills)"
                << " | Ultimate: +" << character.ultimate_bonus_pct << "% (ultimate)\n";
      printHzv(hzv);
      if (character.uses_spirit_gauge)
      {
        std::cout << "  Spirit Gauge: " << gaugeName(gauge.level) << " (x" << mhoMath::spirit_gauge_mult(gauge.level) << ")";
        if (character.hasGaugeDrop())
        {
          const double stack_pct = character.gauge_drop_bonus_pct * gauge.stacks;
          std::cout << " | Gauge drop stacks: " << gauge.stacks << "/" << character.gauge_drop_max_stacks
                    << " (x" << mhoMath::gauge_drop_mult(stack_pct) << " global)";
          if (gauge.pending > 0)
            std::cout << " +" << gauge.pending << " pending";
        }
        std::cout << "\n";
      }

      // Attacks grouped by skill, numbered across all skills
      std::cout << std::fixed << std::setprecision(1);
      std::cout << "\n  " << std::string(49, ' ');
      printDamageHeader();
      std::cout << "\n";
      std::size_t n = 0;
      for (const Skill &skill : skills)
      {
        std::cout << "\n  [" << skill.getName() << "]\n";
        for (const Attack &attack : skill.getSkills())
        {
          ++n;
          std::cout << "  " << std::setw(3) << n << ") " << std::left << std::setw(36)
                    << attack.getName() << std::right << std::setw(7) << attack.getMv() << "%";
          printDamage(attackDamage(calc, attack.getMv(), skill.getType(), gauge));
          if (attack.getGauge() != Gauge::None)
            std::cout << (attack.getGauge() == Gauge::Up ? "  gauge +1" : "  gauge -1");
          std::cout << "\n";
        }
      }

      std::cout << "\n  Combo: ";
      if (hits.empty())
        std::cout << "(empty)\n";
      else
      {
        for (std::size_t i = 0; i < hits.size(); ++i)
          std::cout << (i ? " -> " : "") << hits[i].attack;
        std::cout << "\n  Hits: " << hits.size() << " | Running total: normal " << total.normal
                  << " | crit " << total.crit << " | average " << total.avg << "\n";
      }
      std::cout << std::defaultfloat << std::setprecision(6);

      std::cout << "\n  Pick an attack number, or:  F) Finish   U) Undo last hit   C) Cancel combo";
      if (character.uses_spirit_gauge)
        std::cout << "   G) Set Spirit Gauge";
      std::cout << "\n";
      const int opt = readOption(static_cast<int>(options.size()), character.uses_spirit_gauge ? "FUCG" : "FUC");

      if (opt == -'G')
      {
        gauge.level = readNumber<int>("Spirit Gauge level (0 none, 1 white, 2 yellow, 3 red)", gauge.level, 0,
                                      mhoMath::SPIRIT_GAUGE_MAX);
        if (character.hasGaugeDrop())
        {
          gauge.stacks = readNumber<int>("Gauge drop stacks (active)", gauge.stacks, 0, character.gauge_drop_max_stacks);
          gauge.pending = readNumber<int>("Pending gauge drops", gauge.pending, 0, character.gauge_drop_max_stacks);
        }
        continue;
      }

      if (opt == -'F')
      {
        if (hits.empty())
        {
          std::cout << "  The combo is empty, add at least one attack.\n";
          continue;
        }
        return hits;
      }
      if (opt == -'U')
      {
        if (hits.empty())
          std::cout << "  Nothing to undo.\n";
        else
        {
          std::cout << "  Removed: " << hits.back().attack << "\n";
          gauge = hits.back().gauge; //* back to the gauge before that hit
          hits.pop_back();
        }
        continue;
      }
      if (opt == -'C')
        return std::nullopt;

      const Option &o = options[opt - 1];
      const Damage dmg = attackDamage(calc, o.attack->getMv(), o.skill->getType(), gauge);
      hits.push_back({o.skill->getName(), o.attack->getName(), o.attack->getMv(), o.skill->getType(), gauge, dmg});
      applyGauge(o.attack->getGauge(), o.attack->getMv() > 0); //* the hit uses the gauge it landed with, then changes it
      std::cout << "  + " << o.attack->getName() << std::fixed << std::setprecision(1)
                << ": normal " << dmg.normal << " | crit " << dmg.crit << " | average " << dmg.avg
                << std::defaultfloat << std::setprecision(6) << "\n";
    }
  }

  void showCombos(const std::vector<Combo> &combos)
  {
    title("Session combos");
    if (combos.empty())
    {
      std::cout << "  No combos saved yet.\n";
      return;
    }

    for (std::size_t i = 0; i < combos.size(); ++i)
    {
      const Combo &c = combos[i];
      std::cout << "\n  [" << i + 1 << "] " << c.name << " - " << c.character << "\n";
      printStats(c.stats);
      printBuddy(c.buddy);
      printVisage(*c.visage);
      printArmor(c.armor);
      printHzv(c.hzv);
      printHits(c.hits, c.total());
    }
  }

  //* Recomputes the same combo with no visage and with each of the character's visages, best first
  void compareVisages(const Character &character, const Stats &stats, const BuddyChoice &buddy,
                      const Visage &current, const mhoMath::Hzv &hzv, const ArmorSetup &armor,
                      const std::vector<Hit> &hits)
  {
    struct Row
    {
      const Visage *visage;
      double total;
    };

    std::vector<const Visage *> options = {&NO_VISAGE};
    for (const Visage &v : character.visages())
      options.push_back(&v);

    std::vector<Row> rows;
    double current_total = 0.0;
    for (const Visage *v : options)
    {
      const Calc calc = makeCalc(character, stats, buddy, *v, hzv, armor);
      double total = 0.0;
      for (const Hit &h : hits)
        total += attackDamage(calc, h.mv, h.type, h.gauge).avg; //* compare by average damage
      rows.push_back({v, total});
      if (v == &current)
        current_total = total;
    }
    std::sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) { return a.total > b.total; });

    title("Compare visages (last combo)");
    std::cout << "  Same stats, buddy, armor skills, hitzones and attacks. * = current visage\n\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "  " << std::left << std::setw(4) << "#" << std::setw(30) << "Visage"
              << std::right << std::setw(8) << "Cost" << std::setw(12) << "Avg total"
              << std::setw(12) << "vs current" << "\n";
    std::cout << "  " << std::string(66, '-') << "\n";
    for (std::size_t i = 0; i < rows.size(); ++i)
    {
      const Row &r = rows[i];
      const double diff = current_total > 0 ? (r.total / current_total - 1) * 100 : 0.0;
      std::ostringstream vs;
      vs << std::fixed << std::setprecision(1) << std::showpos << diff << "%";
      std::cout << "  " << std::left << std::setw(4) << i + 1
                << std::setw(30) << (r.visage->getName() + (r.visage == &current ? " *" : ""))
                << std::right << std::setw(8) << r.visage->getCost()
                << std::setw(12) << r.total << std::setw(12) << vs.str() << "\n";
    }
    std::cout << std::defaultfloat << std::setprecision(6);
  }

  //* Character -> stats -> combos, until the user goes back to the main menu
  //* `preset`: stats loaded from the command line, used instead of asking
  void newLoadout(std::vector<Combo> &combos, const std::optional<Stats> &preset)
  {
    const Character *character = chooseCharacter();
    if (!character)
      return;

    Stats stats = preset ? *preset : getStats(character->name);
    BuddyChoice buddy = chooseBuddy();
    const Visage *visage = &chooseVisage(*character);
    ArmorSetup armor = chooseArmor(*character);
    mhoMath::Hzv hzv = fillHzv();
    std::vector<Hit> last_hits; //* attacks of the last finished combo, for comparing visages

    while (true)
    {
      std::optional<std::vector<Hit>> hits = buildCombo(*character, stats, buddy, *visage, hzv, armor);

      if (hits)
      {
        Combo combo{"", character->name, stats, buddy, visage, hzv, *hits, armor};
        last_hits = *hits;

        title("Combo result");
        printStats(stats);
        printBuddy(buddy);
        printVisage(*visage);
        printArmor(armor);
        printHzv(hzv);
        printHits(combo.hits, combo.total());

        std::string name = readLine("\n  Name for this combo/loadout: ");
        if (name.empty())
          name = "Combo " + std::to_string(combos.size() + 1);
        combo.name = name;
        combos.push_back(combo);
        std::cout << "  Saved as \"" << name << "\" (" << combos.size() << " in this session)\n";
      }
      else
        std::cout << "  Combo cancelled.\n";

      title("What next?");
      bool again = true;
      while (again)
      {
        again = false;
        title("What next?");
        std::cout << "  1) New combo with the same setup\n"
                  << "  2) Change stats\n"
                  << "  3) Change buddy\n"
                  << "  4) Change visage\n"
                  << "  5) Change hitzones\n"
                  << "  6) Change armor sets\n"
                  << "  7) Compare visages on the last combo\n"
                  << "  B) Back to main menu\n";

        const int opt = readOption(7, "B");
        if (opt == 2)
          stats = getStats(character->name, stats);
        else if (opt == 3)
          buddy = chooseBuddy();
        else if (opt == 4)
          visage = &chooseVisage(*character);
        else if (opt == 5)
          hzv = fillHzv(hzv);
        else if (opt == 6)
          armor = chooseArmor(*character, armor);
        else if (opt == 7)
        {
          if (last_hits.empty())
            std::cout << "  No finished combo yet.\n";
          else
            compareVisages(*character, stats, buddy, *visage, hzv, armor, last_hits);
          again = true; //* back to this menu after comparing
        }
        else if (opt < 0)
          return;
      }
    }
  }
}

namespace menu
{
  int run(const std::string &stats_path)
  {
    std::vector<Combo> combos; // lives until the program closes

    std::optional<Stats> preset;
    if (!stats_path.empty())
    {
      std::string error;
      preset = statsFile::load(stats_path, error);
      if (!preset)
      {
        std::cerr << "Couldn't load " << stats_path << ": " << error << "\n";
        return 1;
      }
      std::cout << "Using stats from " << stats_path << ":\n";
      printStats(*preset);
    }

    while (true)
    {
      title("MHO Damage Calculator");
      std::cout << "  1) New loadout (choose character)\n"
                << "  2) Show session combos (" << combos.size() << ")\n"
                << "  Q) Quit\n";

      const int opt = readOption(2, "Q");
      if (opt == 1)
        newLoadout(combos, preset);
      else if (opt == 2)
        showCombos(combos);
      else
        return 0;
    }
  }
}
