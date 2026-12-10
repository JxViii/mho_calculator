#ifndef MIDORI_HPP
#define MIDORI_HPP

#include "../../skill.hpp"
#include "../../stats.hpp"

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
    static const std::vector<Skill> &skills();
};

#endif
