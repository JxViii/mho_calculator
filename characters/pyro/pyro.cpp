#include "pyro.hpp"
#include "pyro_skills.hpp"
#include "pyro_visages.hpp"
#include "pyro_armor_sets.hpp"

#include <algorithm>

// Constructors
Pyro::Pyro() : _stats(), _core_passive(0.0f) { Core_Passive(); }

Pyro::Pyro(const Stats &stats) : _stats(stats), _core_passive(0.0f) { Core_Passive(); }

Pyro::Pyro(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage)
    : _stats(ad, elem_ad, aff, elem_crit_percentage, elem_percentage), _core_passive(0.0f)
{
    Core_Passive();
}

// Getters
const Stats &Pyro::getStats() const { return _stats; }
float Pyro::getCorePassive() const { return _core_passive; }

// Character info
const std::vector<Skill> &Pyro::skills() { return pyro::ALL; }
const std::vector<Visage> &Pyro::visages() { return pyro::VISAGES; }
const std::vector<ArmorSet> &Pyro::armorSets() { return pyro::ARMOR_SETS; }

void Pyro::Core_Passive()
{
    //! Every 1% dragon damage, dmg% += 0.2, cap = 22.5%
    //! Every 1 point of elem_ad exceeding 1000 -> dmg% += 0.025

    float elem_percentage = _stats.getElemPercentage();
    int elem_ad = _stats.getElemAd();

    double elem_percentage_bonus = std::clamp(elem_percentage * 0.2, 0.0, 22.5);
    double elem_bonus = (elem_ad > 1000) ? (elem_ad - 1000) * 0.025 : 0.0;

    _core_passive = static_cast<float>(elem_percentage_bonus + elem_bonus);
    // _core_passive = 0.0f;
}
