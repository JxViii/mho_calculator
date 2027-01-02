#include "menu.hpp"

#include "armorSkills/armor_set.hpp"
#include "armorSkills/armor_skills_list.hpp"
#include "buddies/buddies.hpp"
#include "characters/long_sword/midori/midori.hpp"
#include "characters/bow/mc_bow/mc_bow.hpp"
#include "characters/long_sword/mc_ls/mc_ls.hpp"
#include "characters/heavy_bowgun/mc_hbg/mc_hbg.hpp"
#include "helpers/buff.hpp"
#include "helpers/damage.hpp"
#include "helpers/skill.hpp"
#include "helpers/stats.hpp"
#include "helpers/stats_file.hpp"
#include "visages/visage.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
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

  //! Add new characters here: one object per character, alive for the whole program
  //* Everything about a character (data, weapon mechanic, exclusive trait) is in its own class (characters/)
  Midori midori;
  Mc_bow mc_bow;
  Mc_ls mc_ls;
  Mc_hbg mc_hbg;
  const std::vector<Character *> CHARACTERS = {&midori, &mc_bow, &mc_ls, &mc_hbg};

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

    //* Every buff of each active armor skill at its level (a level can have more than one)
    std::vector<Buff> buffs() const
    {
      std::vector<Buff> list;
      for (const ArmorChoice &a : skills)
        for (const Buff &b : a.skill->at(a.level))
          list.push_back(b);
      return list;
    }
  };

  //* Used when no visage is chosen (every buff 0)
  const Visage NO_VISAGE("None");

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

  //* One attack added to a combo. The pointers point into the character's skill lists (they live for the whole program)
  //* `times`: how many times in a row it was fired (1 unless the attack is repeatable, e.g. Wyvernheart)
  struct Hit
  {
    const Skill *skill;
    const Attack *attack;
    int times;
    Damage dmg; //* filled by replay(): the total of all `times` hits
  };

  //* "Wyvernheart x50", or just the name when it was hit once
  std::string hitName(const Hit &h)
  {
    if (h.times > 1)
      return h.attack->getName() + " x" + std::to_string(h.times);
    return h.attack->getName();
  }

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
    std::string insights; 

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
              << " | Dmg " << s.getDmgPercentage() << "%"
              << " | Phys dmg " << s.getPhysPercentage() << "%"
              << " | Food " << s.getFoodDmgPercentage() << "%"
              << " | Apex " << s.getApxLevel() << "\n";
  }

  //* Where a buff goes, as text
  const char *buffTypeName(BuffType t)
  {
    switch (t)
    {
    case BuffType::Global:
      return "global";
    case BuffType::Global_Bucket:
      return "global bucket";
    case BuffType::Elemental:
      return "elem";
    case BuffType::Physical:
      return "phys";
    case BuffType::Elemental_Attack:
      return "elem attack";
    case BuffType::Physical_Attack:
      return "attack";
    case BuffType::Affinity:
      return "affinity";
    case BuffType::Crit:
      return "crit dmg";
    case BuffType::Physical_Crit:
      return "phys crit dmg";
    case BuffType::Elemental_Crit:
      return "elem crit dmg";
    default:
      return "dmg";
    }
  }

  //* One buff as text: "+8% elem", "x1.35 global" (Buff(35, Global)), "+30% global bucket". Conditions aren't shown yet
  std::string buffText(const Buff &b)
  {
    std::ostringstream out;
    if (b.getType() == BuffType::Global)
      out << "x" << 1 + b.getValue() / 100.0 << " global"; //* stored as a percentage: 35 -> x1.35
    else if (b.getType() == BuffType::Physical_Attack || b.getType() == BuffType::Elemental_Attack)
      out << "+" << b.getValue() << " " << buffTypeName(b.getType()); //* flat points, no %: "+50 attack"
    else
      out << "+" << b.getValue() << "% " << buffTypeName(b.getType());
    //* who it's for, if it names an attack or a skill: "Iai Slash", "Spirit Slash skill"
    const std::string target = !b.getAttackName().empty() ? b.getAttackName()
                               : !b.getSkillName().empty() ? b.getSkillName() + " skill" : "";
    if (b.getTiming() == BuffApp::OnHit)
      out << (target.empty() ? " (some hits)" : " (only " + target + ")");
    else if (b.getTiming() == BuffApp::OnCrit)
      out << " (on crits)";
    else if (b.getTiming() == BuffApp::Next)
      out << " (after a matching hit)";
    else if (b.getTiming() == BuffApp::Triggered)
      out << " (from a matching hit on)";
    if (b.getMaxStacks() > 1)
      out << " x up to " << b.getMaxStacks() << " stacks";
    if (!target.empty() && b.getTiming() != BuffApp::OnHit)
      out << " [" << target << "]";
    return out.str();
  }

  //* "+8% elem, +31% elem, +6.08% phys" (or "no buffs")
  std::string buffsText(const std::vector<Buff> &buffs)
  {
    if (buffs.empty())
      return "no buffs";
    std::string text;
    for (std::size_t i = 0; i < buffs.size(); ++i)
      text += (i ? ", " : "") + buffText(buffs[i]);
    return text;
  }

  void printBuddy(const BuddyChoice &b)
  {
    if (!b.buddy)
    {
      std::cout << "  Buddy: none\n";
      return;
    }
    const BuddyTier t = b.buffs();
    std::cout << "  Buddy: " << b.buddy->getName() << " (tier " << b.tier << ") | " << buffsText(t.getBuffs()) << "\n";
  }

  void printVisage(const Visage &v)
  {
    if (&v == &NO_VISAGE)
    {
      std::cout << "  Visage: none\n";
      return;
    }
    std::cout << "  Visage: " << v.getName() << " | " << buffsText(v.getBuffs()) << "\n";
    if (!v.getComment().empty())
      std::cout << "    Note: " << v.getComment() << "\n";
  }

  //* The active insights' names, or "none"
  std::string insightsText(const Character &c)
  {
    std::string text;
    for (const Insight *i : c.insights())
      if (i->getActive())
        text += (text.empty() ? "" : ", ") + i->getName();
    return text.empty() ? "none" : text;
  }

  void printInsights(const std::string &text)
  {
    std::cout << "  Insights: " << text << "\n";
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
    std::cout << "\n    Buffs: " << buffsText(a.buffs()) << "\n";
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
                << std::setw(20) << h.skill->getName()
                << std::setw(36) << hitName(h)
                << std::right << std::setw(8) << h.attack->getMv();
      printDamage(h.dmg);
      std::cout << "\n";
    }

    std::cout << "  " << std::string(101, '-') << "\n";
    std::cout << "  " << std::left << std::setw(62) << "TOTAL";
    printDamage(total);
    std::cout << "\n"
              << std::defaultfloat << std::setprecision(6);
  }

  // ---------- Damage ----------

  //* Everything needed to compute a hit: the setup, plus every buff of the combo
  //* CALC
  struct Calc
  {
    Stats stats; //* the character's stats, as entered (buddy and visage buffs are in `buffs`)
    BuddyTier buddy;
    const Visage *visage;
    mhoMath::Hzv hzv;
    float core_passive; //* from the stats as entered, for the menu. Each hit works it out again with its stat buffs
    Character *character; //* not const: replay() changes its state (gauge, stacks...)
    ArmorSetup armor;
    std::vector<Buff> buffs; //* built once by makeCalc. Not const: replay() turns the Triggered ones on and off
  };

  //* Buffs that are the same for every hit of the combo: stats, buddy, visage, armor
  std::vector<Buff> baseBuffs(const Calc &c)
  {
    const Stats &s = c.stats;
    std::vector<Buff> list = {
        //* External: dmg% bucket, both parts
        Buff(s.getFoodDmgPercentage(), BuffType::External),
        Buff(s.getDmgPercentage(), BuffType::External), //* dmg% from the stats (visage Damage rolls...)
        Buff(mhoMath::apex_bonus(s.getApxLevel()) * 100, BuffType::External), //* apex level -> %
        //* The core passive isn't here: it depends on the stats, so attackDamage() works it out per hit (stat buffs included)

        //* Physical: physical part only
        Buff(s.getPhysPercentage(), BuffType::Physical), //* e.g. Ink of Might "Physical damage +12%"

        //* Elemental: elemental part only
        Buff(s.getElemPercentage(), BuffType::Elemental),
    };

    //* The armor skills' buffs, one per active skill at its level
    for (const Buff &b : c.armor.buffs())
      list.push_back(b);

    //* The buddy's buffs (dmg buff, core passive...) at the chosen tier
    for (const Buff &b : c.buddy.getBuffs())
      list.push_back(b);

    //* The visage's buffs (core, set bonus, potentials...)
    //* OnHit buffs only count on the hits that match (BuffSet checks it)
    //* Triggered buffs count from the first hit that matches (that hit included), replay() keeps them on
    for (const Buff &b : c.visage->getBuffs())
      list.push_back(b);
    return list;
  }

  Calc makeCalc(Character &character, const Stats &base_stats, const BuddyChoice &buddy,
                const Visage &visage, const mhoMath::Hzv &hzv, const ArmorSetup &armor)
  {
    Calc c{
        base_stats,
        buddy.buffs(), &visage, hzv, 0.0f, &character, armor, {}};
    c.core_passive = character.corePassive(c.stats); //* only shown in the menu (attackDamage() uses the buffed stats)
    c.buffs = baseBuffs(c);
    for (const Buff &b : character.buffs())          //* elem spec, Skill Boost, ultimate %
      c.buffs.push_back(b);
    return c;
  }

  //* The stats plus the stat buffs in this set: +Physical Attack, +Elemental Attack, +Affinity
  Stats withStatBuffs(Stats s, const BuffSet &b)
  {
    s.addAd(static_cast<int>(std::lround(b.getBuff(BuffType::Physical_Attack))));
    s.addElemAd(static_cast<int>(std::lround(b.getBuff(BuffType::Elemental_Attack))));
    s.addAff(static_cast<float>(b.getBuff(BuffType::Affinity)));
    return s;
  }

  //* Damage of one attack with the character's CURRENT state (gauge, stacks...). Doesn't change the state
  Damage attackDamage(const Calc &c, const Skill &skill, const Attack &attack)
  {
    //* Fixed damage ignores the part's hitzones: it always hits as HZV 100/100 (stats, buffs and crits still count)
    const mhoMath::Hzv hzv = attack.isFixed() ? mhoMath::Hzv{} : c.hzv; //* Hzv{} = 100 / 100

    std::vector<Buff> list = c.buffs; //* a copy: adding the character's buffs doesn't change c.buffs
    c.character->addHitBuffs(list); //* weapon (Spirit Gauge...) and exclusive trait, from the current state

    //* 1. The stat buffs that apply to this hit go into the stats first (they can be conditional, so it's per hit)
    const Stats s = withStatBuffs(c.stats, BuffSet(list, attack, skill, false));
    //* 2. The core passive reads the stats, so it's worked out with the buffed ones (+affinity -> more core passive)
    list.push_back(Buff(c.character->corePassive(s), BuffType::External));

    //* 3. Only the buffs that apply to this hit: one set for a normal hit, one for a crit (OnCrit buffs only count there)
    const BuffSet normal_buffs(list, attack, skill, false);
    const BuffSet crit_buffs(list, attack, skill, true);

    auto hit = [&](mhoMath::CritMode mode, const BuffSet &buffs)
    {
      const double phys = mhoMath::physical_atk(s.getAd(), s.getAff(), buffs, PHYS_CRIT_DMG_PCT,
                                                hzv.weapon, mode);
      const double elem = mhoMath::elemental_atk(s.getElemAd(), s.getAff(), buffs, s.getElemCrit(),
                                                 hzv.elem, mode);
      return mhoMath::skill_dmg(phys, elem, attack.getMv(), buffs);
    };

    const double normal = hit(mhoMath::CritMode::Normal, normal_buffs);
    const double crit = hit(mhoMath::CritMode::Crit, crit_buffs);
    return {normal, crit, mhoMath::average_hit(normal, crit, s.getAff())};
  }

  //* Plays the combo from the start: fills each hit's damage and leaves the character as it is after the last hit
  //* Used to add a hit, to undo, and to compare visages, so the state is never saved anywhere else
  void replay(Calc &c, std::vector<Hit> &hits)
  {
    c.character->reset();
    for (Buff &b : c.buffs)
      b.reset(); //* Triggered buffs off at the start of the combo

    for (Hit &h : hits)
    {
      h.dmg = {};
      for (int i = 0; i < h.times; ++i) //* a repeatable attack: each hit with the state the previous one left
      {
        h.dmg += attackDamage(c, *h.skill, *h.attack); //* uses the state before this hit
        c.character->nextHit(*h.attack, *h.skill); //* then the hit changes it for the next ones
        for (Buff &b : c.buffs)
          b.nextHit(*h.attack, *h.skill);   //* a Triggered buff turns on if this hit matches
      }
    }
  }

  // ---------- Steps ----------

  //* Returns the chosen character, or nullptr to go back
  Character *chooseCharacter()
  {
    title("Choose a character");
    for (std::size_t i = 0; i < CHARACTERS.size(); ++i)
      std::cout << "  " << i + 1 << ") " << CHARACTERS[i]->name() << "\n";
    std::cout << "  B) Back\n";

    const int opt = readOption(static_cast<int>(CHARACTERS.size()), "B");
    if (opt < 0)
      return nullptr;
    return CHARACTERS[opt - 1];
  }

  //* Asks every stat. If `current` is given, Enter keeps the previous value
  Stats fillStats(const std::string &character, const std::optional<Stats> &current = std::nullopt)
  {
    title(character + " - Stats");
    if (current)
      std::cout << "  (Press Enter to keep the value in [brackets])\n";

    auto cur = [&](auto getter) -> std::optional<decltype(((*current).*getter)())>
    {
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
    s.setDmgPercentage(readNumber<float>("Damage % (e.g. visage Damage rolls)", cur(&Stats::getDmgPercentage)));
    s.setPhysPercentage(readNumber<float>("Physical damage % (physical part only)", cur(&Stats::getPhysPercentage)));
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
    title(character.name() + " - Choose a visage");
    for (std::size_t i = 0; i < list.size(); ++i)
    {
      std::cout << "  " << i + 1 << ") " << list[i].getName() << " | " << buffsText(list[i].getBuffs()) << "\n";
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
    const std::vector<ArmorSet> &sets = character.armorSets();
    title(character.name() + " - Armor presets");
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
                  << " | " << (levels[i] > 0 ? buffsText(s.at(levels[i])) : "off")
                  << " (max: " << buffsText(s.at(s.maxLevel())) << ")\n";
        if (!s.getComment().empty())
          std::cout << "       Note: " << s.getComment() << "\n";
      }
      const bool has_sets = !character.armorSets().empty();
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

  //* Lets the user turn each of the character's insights on or off. Does nothing if the character has none
  void chooseInsights(Character &character)
  {
    const std::vector<Insight *> &list = character.insights();
    if (list.empty())
      return;

    while (true)
    {
      title(character.name() + " - Insights");
      for (std::size_t i = 0; i < list.size(); ++i)
      {
        std::cout << "  " << i + 1 << ") [" << (list[i]->getActive() ? "x" : " ") << "] " << std::left << std::setw(34)
                  << list[i]->getName() << std::right << " cost " << list[i]->getCost();
        if (!list[i]->getBuffs().empty()) //* custom insights make their buffs on each hit, the comment explains them
          std::cout << " | " << buffsText(list[i]->getBuffs());
        std::cout << "\n";
        if (!list[i]->getComment().empty())
          std::cout << "       Note: " << list[i]->getComment() << "\n";
      }
      std::cout << "  (a number turns that insight on/off)\n"
                << "  C) Clear all\n"
                << "  D) Done\n";

      const int opt = readOption(static_cast<int>(list.size()), "CD");
      if (opt == -'D')
        return;
      if (opt == -'C')
        for (Insight *i : list)
          i->setActive(false);
      else
        list[opt - 1]->setActive(!list[opt - 1]->getActive());
    }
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
  std::optional<std::vector<Hit>> buildCombo(Character &character, const Stats &base_stats,
                                             const BuddyChoice &buddy, const Visage &visage,
                                             const mhoMath::Hzv &hzv, const ArmorSetup &armor)
  {
    const std::vector<Skill> &skills = character.skills();
    Calc calc = makeCalc(character, base_stats, buddy, visage, hzv, armor);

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
    replay(calc, hits); //* empty combo: just resets the character (gauge, stacks...) and the Triggered buffs

    while (true)
    {
      Damage total;
      int hit_count = 0; //* counts every hit of a repeated attack (Wyvernheart x50 = 50)
      for (const Hit &h : hits)
      {
        total += h.dmg;
        hit_count += h.times;
      }

      title(character.name() + " - Build combo");
      printBuddy(buddy);
      printVisage(visage);
      printArmor(armor);
      std::cout << "  Core passive: +" << calc.core_passive << "% dmg"
                << " | Elemental specialization: x" << 1 + character.elemSpec() / 100.0 << "\n"
                << "  Skill Boost: +" << character.skillBoost() << "% (skills)"
                << " | Ultimate: +" << character.ultBonus() << "% (ultimate)\n";
      printHzv(hzv);
      const std::string status = character.status(); //* weapon + exclusive trait, empty if they have none
      if (!status.empty())
        std::cout << "  " << status << "\n";

      //* Triggered / Next buffs that are on right now, with their stacks
      std::string active;
      for (const Buff &b : calc.buffs)
        if (b.isActive())
        {
          active += (active.empty() ? "" : ", ") + buffText(Buff(b.getValue(), b.getType()));
          if (b.getMaxStacks() > 1)
            active += " (" + std::to_string(b.getStacks()) + "/" + std::to_string(b.getMaxStacks()) + " stacks)";
        }
      if (!active.empty())
        std::cout << "  Active: " << active << "\n";

      //* Attacks grouped by skill, numbered across all skills. Each one shows its damage if you hit it NOW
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
          printDamage(attackDamage(calc, skill, attack));
          if (attack.getGauge() != Gauge::None)
            std::cout << (attack.getGauge() == Gauge::Up ? "  gauge +1" : "  gauge -1");
          if (attack.getMaxRepeats() > 1)
            std::cout << "  per hit, asks how many (1 to " << attack.getMaxRepeats() << ")";
          if (attack.isFixed())
            std::cout << "  fixed damage (HZV 100/100)";
          std::cout << "\n";
        }
      }

      std::cout << "\n  Combo: ";
      if (hits.empty())
        std::cout << "(empty)\n";
      else
      {
        for (std::size_t i = 0; i < hits.size(); ++i)
          std::cout << (i ? " -> " : "") << hitName(hits[i]);
        std::cout << "\n  Hits: " << hit_count << " | Running total: normal " << total.normal
                  << " | crit " << total.crit << " | average " << total.avg << "\n";
      }
      std::cout << std::defaultfloat << std::setprecision(6);

      std::cout << "\n  Pick an attack number, or:  F) Finish   U) Undo last hit   C) Cancel combo\n";
      const int opt = readOption(static_cast<int>(options.size()), "FUC");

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
          std::cout << "  Removed: " << hitName(hits.back()) << "\n"; //* a repeated attack goes away whole
          hits.pop_back();
          replay(calc, hits); //* back to the state before that hit
        }
        continue;
      }
      if (opt == -'C')
        return std::nullopt;

      const Option &o = options[opt - 1];
      int times = 1;
      const int max_repeats = o.attack->getMaxRepeats();
      if (max_repeats > 1) //* repeatable attack (e.g. Wyvernheart): ask how many times
        times = readNumber<int>(o.attack->getName() + ": how many hits (1 to " + std::to_string(max_repeats) + ")",
                                std::nullopt, 1, max_repeats);
      hits.push_back({o.skill, o.attack, times, {}});
      replay(calc, hits); //* computes the new hit with the current state, then applies its changes
      const Damage &dmg = hits.back().dmg;
      std::cout << "  + " << hitName(hits.back()) << std::fixed << std::setprecision(1)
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
      printInsights(c.insights);
      printHzv(c.hzv);
      printHits(c.hits, c.total());
    }
  }

  //* Recomputes the same combo with no visage and with each of the character's visages, best first
  void compareVisages(Character &character, const Stats &stats, const BuddyChoice &buddy,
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
      Calc calc = makeCalc(character, stats, buddy, *v, hzv, armor);
      std::vector<Hit> replayed = hits;
      replay(calc, replayed); //* same attacks, played again with this visage
      double total = 0.0;
      for (const Hit &h : replayed)
        total += h.dmg.avg; //* compare by average damage
      rows.push_back({v, total});
      if (v == &current)
        current_total = total;
    }
    std::sort(rows.begin(), rows.end(), [](const Row &a, const Row &b)
              { return a.total > b.total; });

    title("Compare visages (last combo)");
    std::cout << "  Same stats, buddy, armor skills, hitzones and attacks. * = current visage\n\n";
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "  " << std::left << std::setw(4) << "#" << std::setw(30) << "Visage"
              << std::right << std::setw(12) << "Avg total"
              << std::setw(12) << "vs current" << "\n";
    std::cout << "  " << std::string(58, '-') << "\n";
    for (std::size_t i = 0; i < rows.size(); ++i)
    {
      const Row &r = rows[i];
      const double diff = current_total > 0 ? (r.total / current_total - 1) * 100 : 0.0;
      std::ostringstream vs;
      vs << std::fixed << std::setprecision(1) << std::showpos << diff << "%";
      std::cout << "  " << std::left << std::setw(4) << i + 1
                << std::setw(30) << (r.visage->getName() + (r.visage == &current ? " *" : ""))
                << std::right << std::setw(12) << r.total << std::setw(12) << vs.str() << "\n";
    }
    std::cout << std::defaultfloat << std::setprecision(6);
  }

  //* Character -> stats -> combos, until the user goes back to the main menu
  //* `preset`: stats loaded from the command line, used instead of asking
  void newLoadout(std::vector<Combo> &combos, const std::optional<Stats> &preset)
  {
    Character *character = chooseCharacter();
    if (!character)
      return;

    Stats stats = preset ? *preset : getStats(character->name());
    BuddyChoice buddy = chooseBuddy();
    const Visage *visage = &chooseVisage(*character);
    ArmorSetup armor = chooseArmor(*character);
    for (Insight *i : character->insights())
      i->setActive(false); //* a new loadout starts with no insights
    chooseInsights(*character);
    mhoMath::Hzv hzv = fillHzv();
    std::vector<Hit> last_hits; //* attacks of the last finished combo, for comparing visages

    while (true)
    {
      std::optional<std::vector<Hit>> hits = buildCombo(*character, stats, buddy, *visage, hzv, armor);

      if (hits)
      {
        Combo combo{"", character->name(), stats, buddy, visage, hzv, *hits, armor, insightsText(*character)};
        last_hits = *hits;

        title("Combo result");
        printStats(stats);
        printBuddy(buddy);
        printVisage(*visage);
        printArmor(armor);
        printInsights(combo.insights);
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
                  << "  8) Change insights\n"
                  << "  B) Back to main menu\n";

        const int opt = readOption(8, "B");
        if (opt == 2)
          stats = getStats(character->name(), stats);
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
        else if (opt == 8)
        {
          if (character->insights().empty())
            std::cout << "  " << character->name() << " has no insights yet.\n";
          else
            chooseInsights(*character);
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
