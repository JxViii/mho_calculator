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
    //* Skill Boost V gives skills +1.8% dmg (VI = 3.6, VII = 5.4), but like the ultimate engraving
    //* it's already included in the skills' motion values, so adding it again would count it twice
    static constexpr double SKILL_BOOST_PCT = 1.8;
    //* Final Curtain VII gives +150% ultimate dmg, but it's already included in Final Curtain's motion values
    //* (the in-game skill description shows them after engravings), so adding it again would count it twice
    static constexpr double ULTIMATE_BONUS_PCT = 0.0;
    static constexpr bool USES_SPIRIT_GAUGE = true;      //* white x1.05, yellow x1.10, red x1.20
    static constexpr double GAUGE_DROP_BONUS_PCT = 5.0;  //* +5% dmg each time the gauge drops a level
    static constexpr int GAUGE_DROP_MAX_STACKS = 3;
    static const std::vector<Skill> &skills();
    static const std::vector<Visage> &visages(); //* the only visages offered for Midori
};

#endif
