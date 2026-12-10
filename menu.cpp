#include "menu.hpp"

#include "buddies/buddies.hpp"
#include "characters/midori/midori.hpp"
#include "helpers/damage.hpp"
#include "helpers/skill.hpp"
#include "helpers/stats.hpp"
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
    float (*corePassive)(const Stats &); //* dmg% bonus from the character's core passive
    double elemental_specialization;     //* multiplier to the total damage of every attack (1.0 = none)
    double skill_boost_pct;              //* dmg% for SkillType::Skill moves (Skill Boost engraving)
    double ultimate_bonus_pct;           //* dmg% for SkillType::Ultimate moves (ultimate engraving)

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
    {Midori::NAME, &Midori::skills, &Midori::visages, [](const Stats &s) { return Midori(s).getCorePassive(); },
     Midori::ELEMENTAL_SPECIALIZATION, Midori::SKILL_BOOST_PCT, Midori::ULTIMATE_BONUS_PCT},
  };

  //* Chosen buddy and tier (no buddy = every buff 0)
  struct BuddyChoice
  {
    const Buddy *buddy = nullptr;
    int tier = 1;

    BuddyTier buffs() const { return buddy ? buddy->tier(tier) : BuddyTier{}; }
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

  struct Hit
  {
    std::string skill;
    std::string attack;
    float mv;
    SkillType type;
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
              << std::setw(30) << "Attack"
              << std::right << std::setw(8) << "MV %";
    printDamageHeader();
    std::cout << "\n  " << std::string(95, '-') << "\n";

    for (std::size_t i = 0; i < hits.size(); ++i)
    {
      const Hit &h = hits[i];
      std::cout << "  " << std::left
                << std::setw(4) << i + 1
                << std::setw(20) << h.skill
                << std::setw(30) << h.attack
                << std::right << std::setw(8) << h.mv;
      printDamage(h.dmg);
      std::cout << "\n";
    }

    std::cout << "  " << std::string(95, '-') << "\n";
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
  };

  Calc makeCalc(const Character &character, const Stats &base_stats, const BuddyChoice &buddy,
                const Visage &visage, const mhoMath::Hzv &hzv)
  {
    Calc c{withVisage(withBuddy(base_stats, buddy.buffs()), visage), buddy.buffs(), &visage, hzv, 0.0f,
           character.elemental_specialization, &character};
    c.core_passive = character.corePassive(c.stats); //* uses the stats with buddy + visage
    return c;
  }

  Damage attackDamage(const Calc &c, float mv, SkillType type)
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

    auto hit = [&](mhoMath::CritMode mode) {
      const double phys = mhoMath::physical_atk(s.getAd(), s.getAff(), buffs, PHYS_CRIT_DMG_PCT,
                                                c.hzv.weapon, mode);
      const double elem = mhoMath::elemental_atk(s.getElemAd(), s.getAff(), s.getElemPercentage(), buffs,
                                                 s.getElemCrit(), c.hzv.elem, mode);
      return mhoMath::skill_dmg(phys, elem, mv, c.elemental_specialization);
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
                                             const mhoMath::Hzv &hzv)
  {
    const std::vector<Skill> &skills = character.skills();
    const Calc calc = makeCalc(character, base_stats, buddy, visage, hzv);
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

    while (true)
    {
      Damage total;
      for (const Hit &h : hits)
        total += h.dmg;

      title(character.name + " - Build combo");
      printBuddy(buddy);
      printVisage(visage);
      std::cout << "  Core passive: +" << core_passive << "% dmg"
                << " | Elemental specialization: x" << calc.elemental_specialization << "\n"
                << "  Skill Boost: +" << character.skill_boost_pct << "% (skills)"
                << " | Ultimate: +" << character.ultimate_bonus_pct << "% (ultimate)\n";
      printHzv(hzv);

      // Attacks grouped by skill, numbered across all skills
      std::cout << std::fixed << std::setprecision(1);
      std::cout << "\n  " << std::string(43, ' ');
      printDamageHeader();
      std::cout << "\n";
      std::size_t n = 0;
      for (const Skill &skill : skills)
      {
        std::cout << "\n  [" << skill.getName() << "]\n";
        for (const Attack &attack : skill.getSkills())
        {
          ++n;
          std::cout << "  " << std::setw(3) << n << ") " << std::left << std::setw(30)
                    << attack.getName() << std::right << std::setw(7) << attack.getMv() << "%";
          printDamage(attackDamage(calc, attack.getMv(), skill.getType()));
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
          std::cout << "  Removed: " << hits.back().attack << "\n";
          hits.pop_back();
        }
        continue;
      }
      if (opt == -'C')
        return std::nullopt;

      const Option &o = options[opt - 1];
      const Damage dmg = attackDamage(calc, o.attack->getMv(), o.skill->getType());
      hits.push_back({o.skill->getName(), o.attack->getName(), o.attack->getMv(), o.skill->getType(), dmg});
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
      printHzv(c.hzv);
      printHits(c.hits, c.total());
    }
  }

  //* Recomputes the same combo with no visage and with each of the character's visages, best first
  void compareVisages(const Character &character, const Stats &stats, const BuddyChoice &buddy,
                      const Visage &current, const mhoMath::Hzv &hzv, const std::vector<Hit> &hits)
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
      const Calc calc = makeCalc(character, stats, buddy, *v, hzv);
      double total = 0.0;
      for (const Hit &h : hits)
        total += attackDamage(calc, h.mv, h.type).avg; //* compare by average damage
      rows.push_back({v, total});
      if (v == &current)
        current_total = total;
    }
    std::sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) { return a.total > b.total; });

    title("Compare visages (last combo)");
    std::cout << "  Same stats, buddy, hitzones and attacks. * = current visage\n\n";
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
  void newLoadout(std::vector<Combo> &combos)
  {
    const Character *character = chooseCharacter();
    if (!character)
      return;

    Stats stats = fillStats(character->name);
    BuddyChoice buddy = chooseBuddy();
    const Visage *visage = &chooseVisage(*character);
    mhoMath::Hzv hzv = fillHzv();
    std::vector<Hit> last_hits; //* attacks of the last finished combo, for comparing visages

    while (true)
    {
      std::optional<std::vector<Hit>> hits = buildCombo(*character, stats, buddy, *visage, hzv);

      if (hits)
      {
        Combo combo{"", character->name, stats, buddy, visage, hzv, *hits};
        last_hits = *hits;

        title("Combo result");
        printStats(stats);
        printBuddy(buddy);
        printVisage(*visage);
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
                  << "  6) Compare visages on the last combo\n"
                  << "  B) Back to main menu\n";

        const int opt = readOption(6, "B");
        if (opt == 2)
          stats = fillStats(character->name, stats);
        else if (opt == 3)
          buddy = chooseBuddy();
        else if (opt == 4)
          visage = &chooseVisage(*character);
        else if (opt == 5)
          hzv = fillHzv(hzv);
        else if (opt == 6)
        {
          if (last_hits.empty())
            std::cout << "  No finished combo yet.\n";
          else
            compareVisages(*character, stats, buddy, *visage, hzv, last_hits);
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
  void run()
  {
    std::vector<Combo> combos; // lives until the program closes

    while (true)
    {
      title("MHO Damage Calculator");
      std::cout << "  1) New loadout (choose character)\n"
                << "  2) Show session combos (" << combos.size() << ")\n"
                << "  Q) Quit\n";

      const int opt = readOption(2, "Q");
      if (opt == 1)
        newLoadout(combos);
      else if (opt == 2)
        showCombos(combos);
      else
        return;
    }
  }
}
