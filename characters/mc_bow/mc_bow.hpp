#ifndef MC_BOW_HPP
#define MC_BOW_HPP

#include "../../helpers/skill.hpp"
#include "../../helpers/stats.hpp"
#include "../../visages/visage.hpp"
#include "../../armorSkills/armor_set.hpp"


#include <vector>

class Mc_bow
{
  private:
    Stats _stats;
    float _core_passive;

    void Core_Passive();

  public:
    // Constructors
    Mc_bow();
    explicit Mc_bow(const Stats &stats);
    Mc_bow(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage);
    // Getters
    const Stats &getStats() const;
    float getCorePassive() const; //* dmg% bonus from the core passive

    // Character info (same for every Mc_bow, used by the menu)
    static constexpr const char *NAME = "Mc_bow";
    static constexpr double ELEMENTAL_SPECIALIZATION = 1.25; //* x1.35 to the total damage (but MC is reduced by 5%)
    // static constexpr double ELEMENTAL_SPECIALIZATION = 1; //* x1.35 to the total damage (but MC is reduced by 5%)
    static constexpr double SKILL_BOOST_PCT = 5.4;   //* 
    static constexpr double ULTIMATE_BONUS_PCT = 0.0; //*
    static constexpr bool USES_SPIRIT_GAUGE = false;      //* white x1.05, yellow x1.10, red x1.20
    static const std::vector<Skill> &skills();
    static const std::vector<Visage> &visages(); //* the only visages offered for Mc_bow
    static const std::vector<ArmorSet> &armorSets(); //* the armor sets that can be preloaded for Mc_bow
};

#endif // MC_BOW_HPP