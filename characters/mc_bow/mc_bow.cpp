#include "mc_bow.hpp"
#include "mc_bow_skills.hpp"
#include "mc_bow_visages.hpp"
#include "mc_bow_armor_sets.hpp"

#include <algorithm>

//Constructors
Mc_bow::Mc_bow() : _stats(), _core_passive(0.0f) { 
    Core_Passive();
}
Mc_bow::Mc_bow(const Stats &stats) : _stats(stats), _core_passive(0.0f) { 
    Core_Passive(); 
}
Mc_bow::Mc_bow(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage)
    : _stats(ad, elem_ad, aff, elem_crit_percentage, elem_percentage), _core_passive(0.0f) {
    Core_Passive();
}
// Getters
const Stats &Mc_bow::getStats() const { return _stats; }
float Mc_bow::getCorePassive() const { return _core_passive; }

// Character info
const std::vector<Skill> &Mc_bow::skills() { return mc_bow::ALL; }
const std::vector<Visage> &Mc_bow::visages() { return mc_bow::VISAGES; }
const std::vector<ArmorSet> &Mc_bow::armorSets() { return mc_bow::ARMOR_SETS; }

void Mc_bow::Core_Passive(){
    //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
    //! Every 1 point of elem_ad exceeding 1000 -> dmg% += 0.025

    float aff = _stats.getAff();
    int elem_ad = _stats.getElemAd();

    double aff_bonus = std::clamp(aff * 0.25, 0.0, 22.5);
    double elem_bonus = (elem_ad > 1000) ? (elem_ad - 1000) * 0.025 : 0.0;

    // _core_passive = 0.0f;
    _core_passive = static_cast<float>(aff_bonus + elem_bonus);
}