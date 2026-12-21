#ifndef PYRO_HPP
#define PYRO_HPP

#include "../../helpers/skill.hpp"
#include "../../helpers/stats.hpp"
#include "../../visages/visage.hpp"
#include "../../armorSkills/armor_set.hpp"


#include <vector>

class Pyro
{
  private:
    Stats _stats;
    float _core_passive;

    void Core_Passive();

  public:
    // Constructors
    Pyro();
    explicit Pyro(const Stats &stats);
    Pyro(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage);
    // Getters
    const Stats &getStats() const;
    float getCorePassive() const; //* dmg% bonus from the core passive

    // Character info (same for every Pyro, used by the menu)
    static constexpr const char *NAME = "Pyro";
    static constexpr double ELEMENTAL_SPECIALIZATION = 1.35; //* x1.35 to the total damage of every attack (skills and basic attacks)
    static constexpr double SKILL_BOOST_PCT = 5.4; //Skill Boost engrave additional damage
    static constexpr double ULTIMATE_BONUS_PCT = 0.0;
    static constexpr bool USES_SPIRIT_GAUGE = false;      //* white x1.05, yellow x1.10, red x1.20
    static const std::vector<Skill> &skills();
    static const std::vector<Visage> &visages(); //* the only visages offered for Pyro
    static const std::vector<ArmorSet> &armorSets(); //* the armor sets that can be preloaded for Pyro
};

#endif
