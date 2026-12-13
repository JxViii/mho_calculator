#include "midori.hpp"
#include "midori_skills.hpp"
#include "midori_visages.hpp"

#include <algorithm>

// Constructors
Midori::Midori() : _stats(), _core_passive(0.0f) { Core_Passive(); }

Midori::Midori(const Stats &stats) : _stats(stats), _core_passive(0.0f) { Core_Passive(); }

Midori::Midori(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage)
    : _stats(ad, elem_ad, aff, elem_crit_percentage, elem_percentage), _core_passive(0.0f)
{
    Core_Passive();
}

// Getters
const Stats &Midori::getStats() const { return _stats; }
float Midori::getCorePassive() const { return _core_passive; }

// Character info
const std::vector<Skill> &Midori::skills() { return midori::ALL; }
const std::vector<Visage> &Midori::visages() { return midori::VISAGES; }

void Midori::Core_Passive()
{
    //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
    //! Every 1 point of elem_ad exceeding 1000 -> dmg% += 0.025

    float aff = _stats.getAff();
    int elem_ad = _stats.getElemAd();

    double aff_bonus = std::clamp(aff * 0.25, 0.0, 22.5);
    double elem_bonus = (elem_ad > 1000) ? (elem_ad - 1000) * 0.025 : 0.0;

    //* + Midori's unknown hidden bonus, which also goes into the Dmg% bucket (see HIDDEN_DMG_PCT)
    _core_passive = static_cast<float>(aff_bonus + elem_bonus + HIDDEN_DMG_PCT);
    // _core_passive = 0.0f;
}
