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
    static constexpr double ELEMENTAL_SPECIALIZATION = 1.35; //* x1.35 to the total damage of every attack (skills and basic attacks)
    static constexpr double SKILL_BOOST_PCT = 3.6;
    //* Unknown Midori-only +2.23% dmg (Dmg% bucket). Found by matching 14 in-game hits; source not identified yet
    static constexpr double ULTIMATE_BONUS_PCT = 0.0;
    static constexpr double HIDDEN_DMG_PCT = 0.00;
    static constexpr bool USES_SPIRIT_GAUGE = true;      //* white x1.05, yellow x1.10, red x1.20
    static constexpr double GAUGE_DROP_BONUS_PCT = 5.0;  //* +5% dmg each time the gauge drops a level
    static constexpr int GAUGE_DROP_MAX_STACKS = 3;
    static const std::vector<Skill> &skills();
    static const std::vector<Visage> &visages(); //* the only visages offered for Midori
};

#endif
