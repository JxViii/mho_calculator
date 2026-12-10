#include "menu.hpp"

#include "characters/midori/midori.hpp"
#include "damage.hpp"
#include "skill.hpp"
#include "stats.hpp"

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
  constexpr double PHYS_CRIT_DMG_PER = 0.0;

  // ---------- Data ----------

  struct Character
  {
    std::string name;
    const std::vector<Skill> &(*skills)();
    float (*corePassive)(const Stats &); //* dmg% bonus from the character's core passive
  };

  //! Add new characters here
  const std::vector<Character> CHARACTERS = {
    {Midori::NAME, &Midori::skills, [](const Stats &s) { return Midori(s).getCorePassive(); }},
  };

  struct Hit
  {
    std::string skill;
    std::string attack;
    float mv;
    double dmg;
  };

  struct Combo
  {
    std::string name;
    std::string character;
    Stats stats;
    mhoMath::Hzv hzv;
    std::vector<Hit> hits;

    double total() const
    {
      double sum = 0.0;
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

  void printHzv(const mhoMath::Hzv &h)
  {
    std::cout << "  HZV weapon " << h.weapon << " | HZV elem " << h.elem << "\n";
  }

  void printHits(const std::vector<Hit> &hits, double total)
  {
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "  " << std::left
              << std::setw(4) << "#"
              << std::setw(20) << "Skill"
              << std::setw(30) << "Attack"
              << std::right << std::setw(8) << "MV %"
              << std::setw(12) << "Damage" << "\n";
    std::cout << "  " << std::string(74, '-') << "\n";

    for (std::size_t i = 0; i < hits.size(); ++i)
    {
      const Hit &h = hits[i];
      std::cout << "  " << std::left
                << std::setw(4) << i + 1
                << std::setw(20) << h.skill
                << std::setw(30) << h.attack
                << std::right << std::setw(8) << h.mv
                << std::setw(12) << h.dmg << "\n";
    }

    std::cout << "  " << std::string(74, '-') << "\n";
    std::cout << "  " << std::left << std::setw(62) << "TOTAL"
              << std::right << std::setw(12) << total << "\n";
    std::cout << std::defaultfloat << std::setprecision(6);
  }

  // ---------- Damage ----------

  double attackDamage(const Stats &s, const mhoMath::Hzv &hzv, float core_passive, float mv)
  {
    const mhoMath::Buffs buffs{static_cast<double>(s.getFoodDmgPercentage()), s.getApxLevel(), core_passive};

    const double phys = mhoMath::physical_atk(s.getAd(), s.getAff(), buffs, PHYS_CRIT_DMG_PER,
                                              hzv.weapon);
    const double elem = mhoMath::elemental_atk(s.getElemAd(), s.getAff(), s.getElemPercentage(), buffs,
                                               s.getElemCrit(), hzv.elem);
    return mhoMath::skill_dmg(phys, elem, mv);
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
  std::optional<std::vector<Hit>> buildCombo(const Character &character, const Stats &stats,
                                             const mhoMath::Hzv &hzv)
  {
    const std::vector<Skill> &skills = character.skills();
    const float core_passive = character.corePassive(stats);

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
      double total = 0.0;
      for (const Hit &h : hits)
        total += h.dmg;

      title(character.name + " - Build combo");
      std::cout << "  Core passive: +" << core_passive << "% dmg\n";
      printHzv(hzv);

      // Attacks grouped by skill, numbered across all skills
      std::cout << std::fixed << std::setprecision(1);
      std::size_t n = 0;
      for (const Skill &skill : skills)
      {
        std::cout << "\n  [" << skill.getName() << "]\n";
        for (const Attack &attack : skill.getSkills())
        {
          ++n;
          std::cout << "  " << std::setw(3) << n << ") " << std::left << std::setw(30)
                    << attack.getName() << std::right << std::setw(7) << attack.getMv() << "%"
                    << std::setw(10) << attackDamage(stats, hzv, core_passive, attack.getMv())
                    << " dmg\n";
        }
      }

      std::cout << "\n  Combo: ";
      if (hits.empty())
        std::cout << "(empty)\n";
      else
      {
        for (std::size_t i = 0; i < hits.size(); ++i)
          std::cout << (i ? " -> " : "") << hits[i].attack;
        std::cout << "\n  Hits: " << hits.size() << " | Running total: " << total << "\n";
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
      const double dmg = attackDamage(stats, hzv, core_passive, o.attack->getMv());
      hits.push_back({o.skill->getName(), o.attack->getName(), o.attack->getMv(), dmg});
      std::cout << "  + " << o.attack->getName() << ": " << std::fixed << std::setprecision(1)
                << dmg << " dmg" << std::defaultfloat << std::setprecision(6) << "\n";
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
      printHzv(c.hzv);
      printHits(c.hits, c.total());
    }
  }

  //* Character -> stats -> combos, until the user goes back to the main menu
  void newLoadout(std::vector<Combo> &combos)
  {
    const Character *character = chooseCharacter();
    if (!character)
      return;

    Stats stats = fillStats(character->name);
    mhoMath::Hzv hzv = fillHzv();

    while (true)
    {
      std::optional<std::vector<Hit>> hits = buildCombo(*character, stats, hzv);

      if (hits)
      {
        Combo combo{"", character->name, stats, hzv, *hits};

        title("Combo result");
        printStats(stats);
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
      std::cout << "  1) New combo with the same stats and hitzones\n"
                << "  2) Change stats\n"
                << "  3) Change hitzones\n"
                << "  B) Back to main menu\n";

      const int opt = readOption(3, "B");
      if (opt == 2)
        stats = fillStats(character->name, stats);
      else if (opt == 3)
        hzv = fillHzv(hzv);
      else if (opt < 0)
        return;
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
