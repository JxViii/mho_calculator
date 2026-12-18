#include "mc_ls.hpp"
#include "mc_ls_skills.hpp"
#include "mc_ls_visages.hpp"
#include "mc_ls_armor_sets.hpp"

#include <algorithm>

// Constructors
Mc_ls::Mc_ls() : _stats(), _core_passive(0.0f) { Core_Passive(); }

Mc_ls::Mc_ls(const Stats &stats) : _stats(stats), _core_passive(0.0f) { Core_Passive(); }

Mc_ls::Mc_ls(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage)
    : _stats(ad, elem_ad, aff, elem_crit_percentage, elem_percentage), _core_passive(0.0f)
{
    Core_Passive();
}

// Getters
const Stats &Mc_ls::getStats() const { return _stats; }
float Mc_ls::getCorePassive() const { return _core_passive; }

// Character info
const std::vector<Skill> &Mc_ls::skills() { return mc_ls::ALL; }
const std::vector<Visage> &Mc_ls::visages() { return mc_ls::VISAGES; }
const std::vector<ArmorSet> &Mc_ls::armorSets() { return mc_ls::ARMOR_SETS; }
void Mc_ls::Core_Passive()
{
    //! Hunting Technique IV (only with an elemental specialization active):
    //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
    //! Every 100 points of elem_ad above 1000 -> dmg% += 2.5 (= 0.025 per point)

    float aff = _stats.getAff();
    int elem_ad = _stats.getElemAd();

    double aff_bonus = std::clamp(aff * 0.25, 0.0, 22.5);
    double elem_bonus = (elem_ad > 1000) ? (elem_ad - 1000) * 0.025 : 0.0;

    _core_passive = static_cast<float>(aff_bonus + elem_bonus);
    _core_passive = 0.0f;
}
