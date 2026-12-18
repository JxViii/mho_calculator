#ifndef MC_LS_HPP
#define MC_LS_HPP

#include "../../helpers/skill.hpp"
#include "../../helpers/stats.hpp"
#include "../../visages/visage.hpp"
#include "../../armorSkills/armor_set.hpp"

#include <vector>

//! Fated Adventurer (MC) with the Long Sword, Classic moveset
class Mc_ls
{
  private:
    Stats _stats;
    float _core_passive;

    void Core_Passive();

  public:
    // Constructors
    Mc_ls();
    explicit Mc_ls(const Stats &stats);
    Mc_ls(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage);
    // Getters
    const Stats &getStats() const;
    float getCorePassive() const; //* dmg% bonus from the core passive

    // Character info (same for every Mc_ls, used by the menu)
    static constexpr const char *NAME = "MC LS";
    //* All Elemental Specialization Bonus VII: 35% more total damage with any elemental weapon
    static constexpr double ELEMENTAL_SPECIALIZATION = 1.25;
    //* Skill Boost VII gives skills +5.4% dmg, but like Midori's it's already included in the
    //* skills' motion values, so adding it again would count it twice
    static constexpr double SKILL_BOOST_PCT = 0.0;
    static constexpr double ULTIMATE_BONUS_PCT = 0.0;
    static constexpr bool USES_SPIRIT_GAUGE = true;      //* white x1.05, yellow x1.10, red x1.20
    static const std::vector<Skill> &skills();
    static const std::vector<Visage> &visages(); //* the only visages offered for MC LS
    static const std::vector<ArmorSet> &armorSets(); //* the armor sets that can be preloaded for MC LS
};

#endif // MC_LS_HPP
