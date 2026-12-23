#include "mc_bow.hpp"
#include "mc_bow_skills.hpp"
#include "mc_bow_visages.hpp"
#include "mc_bow_armor_sets.hpp"

#include <algorithm>

// ---------- Data ----------

const std::vector<Skill> &Mc_bow::skills() const { return mc_bow::ALL; }
const std::vector<Visage> &Mc_bow::visages() const { return mc_bow::VISAGES; }
const std::vector<ArmorSet> &Mc_bow::armorSets() const { return mc_bow::ARMOR_SETS; }

float Mc_bow::corePassive(const Stats &s) const
{
  //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
  //! Every 1 point of elem_ad exceeding 1000 -> dmg% += 0.025
  const double aff_bonus = std::clamp(s.getAff() * 0.25, 0.0, 22.5);
  const double elem_bonus = (s.getElemAd() > 1000) ? (s.getElemAd() - 1000) * 0.025 : 0.0;
  return static_cast<float>(aff_bonus + elem_bonus);
}
