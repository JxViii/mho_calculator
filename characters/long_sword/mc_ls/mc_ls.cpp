#include "mc_ls.hpp"
#include "mc_ls_skills.hpp"
#include "mc_ls_visages.hpp"
#include "mc_ls_armor_sets.hpp"

#include <algorithm>

// ---------- Data ----------

const std::vector<Skill> &Mc_ls::skills() const { return mc_ls::ALL; }
const std::vector<Visage> &Mc_ls::visages() const { return mc_ls::VISAGES; }
const std::vector<ArmorSet> &Mc_ls::armorSets() const { return mc_ls::ARMOR_SETS; }

float Mc_ls::corePassive(const Stats &s) const
{
  //! Hunting Technique IV (only with an elemental specialization active):
  //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
  //! Every 100 points of elem_ad above 1000 -> dmg% += 2.5 (= 0.025 per point)
  const double aff_bonus = std::clamp(s.getAff() * 0.25, 0.0, 22.5);
  const double elem_bonus = (s.getElemAd() > 1000) ? (s.getElemAd() - 1000) * 0.025 : 0.0;
  return static_cast<float>(aff_bonus + elem_bonus);
}
