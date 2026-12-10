#ifndef MIDORI_HPP
#define MIDORI_HPP

#include "../../helpers/skill.hpp"
#include "../../helpers/stats.hpp"
#include "../../visages/visage.hpp"

#include <vector>

class Midori
{
  private:
    Stats _stats;
    float _core_passive;

    void Core_Passive();

  public:
    // Constructors
    Midori();
    explicit Midori(const Stats &stats);
    Midori(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage);
    // Getters
    const Stats &getStats() const;
    float getCorePassive() const; //* dmg% bonus from the core passive

    // Character info (same for every Midori, used by the menu)
    static constexpr const char *NAME = "Midori";
    static constexpr double ELEMENTAL_SPECIALIZATION = 1.35; //* x1.35 to the total damage of every attack
    static constexpr double SKILL_BOOST_PCT = 1.8;   //* Skill Boost V: skills (not ultimate) +1.8% dmg (VI = 3.6, VII = 5.4)
    static constexpr double ULTIMATE_BONUS_PCT = 150.0; //* Final Curtain VII: ultimate +150% dmg
    static constexpr bool USES_SPIRIT_GAUGE = true;      //* white x1.05, yellow x1.10, red x1.20
    static constexpr double GAUGE_DROP_BONUS_PCT = 5.0;  //* +5% dmg each time the gauge drops a level
    static constexpr int GAUGE_DROP_MAX_STACKS = 3;
    static const std::vector<Skill> &skills();
    static const std::vector<Visage> &visages(); //* the only visages offered for Midori
};

#endif
