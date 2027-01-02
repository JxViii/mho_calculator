#include "mc_hbg.hpp"
#include "mc_hbg_skills.hpp"
#include "mc_hbg_visages.hpp"
#include "mc_hbg_armor_sets.hpp"

#include <algorithm>

// ---------- Data ----------

const std::vector<Skill> &Mc_hbg::skills() const { return mc_hbg::ALL; }
const std::vector<Visage> &Mc_hbg::visages() const { return mc_hbg::VISAGES; }
const std::vector<ArmorSet> &Mc_hbg::armorSets() const { return mc_hbg::ARMOR_SETS; }

float Mc_hbg::corePassive(const Stats &s) const
{
  //! Same as MC LS and MC bow (Hunting Technique IV). Not checked on the HBG yet
  //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
  //! Every 1 point of elem_ad exceeding 1000 -> dmg% += 0.025
  const double aff_bonus = std::clamp(s.getAff() * 0.25, 0.0, 22.5);
  const double elem_bonus = (s.getElemAd() > 1000) ? (s.getElemAd() - 1000) * 0.025 : 0.0;
  return static_cast<float>(aff_bonus + elem_bonus);
}
