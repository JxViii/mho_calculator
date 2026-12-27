#ifndef DAMAGE_HPP
#define DAMAGE_HPP

#include <algorithm>
#include "buff.hpp"
#include <vector>

namespace mhoMath
{
  /*
  # damage = (phys + elem) * MV * 0.4 * Globals (each one multiplies) * Global bucket (1 + their sum)
  # phys = physAtk * crit * (1 + dmg% + phys dmg% + visage phys buffs) * hzv_weapon / 100
  # elem = elemAtk * crit * (1 + dmg% + elem dmg% + elemental buffs) * hzv_elem / 100
  # crit: Normal = x1, Crit = x(1 + 0.25 + crit dmg), Average = weighted by affinity
  # every *_pct value is a percentage (10 = 10%)
  */

  // ---------- Constants ----------

  constexpr double CRIT_BONUS = 0.25;      //* base crit: +25%
  constexpr double APEX_BASE = 0.20;       //* apex traveler dmg bonus
  constexpr double APEX_PER_LEVEL = 0.001; //* +0.1% per apex level after 1
  constexpr int DEFAULT_HZV_WEAPON = 100;  //* physical hitzone
  constexpr int DEFAULT_HZV_ELEM = 100;    //* elemental hitzone

  // ---------- Inputs ----------

  //* Hitzone values of the part being hit (100 = 1:1)
  struct Hzv
  {
    int weapon = DEFAULT_HZV_WEAPON; //* physical (weapon type)
    int elem = DEFAULT_HZV_ELEM;     //* element type
  };

  // ---------- Helpers ----------

  constexpr double pct(double x) { return x / 100.0; }

  //* Apex 0 = no bonus, otherwise APEX_BASE + APEX_PER_LEVEL * (level - 1)
  //! I need to preprocess APEX LEVEL: Buff(apex_bonus(lvl) * 100, BuffType::External)
  constexpr double apex_bonus(int apx_lvl)
  {
    return apx_lvl > 0 ? APEX_BASE + APEX_PER_LEVEL * (apx_lvl - 1) : 0.0;
  }

  //* Which hit to compute: no crit, a guaranteed crit, or the average weighted by affinity
  enum class CritMode
  {
    Normal,
    Crit,
    Average
  };

  //* Average crit multiplier: (1 - p) * 1 + p * (1 + 0.25 + crit dmg)
  constexpr double crit_factor(double aff, double crit_dmg_pct, double crit_dmg_buffs_pct)
  {
    const double p = std::clamp(pct(aff), 0.0, 1.0);
    return 1 + p * (CRIT_BONUS + pct(crit_dmg_pct) + crit_dmg_buffs_pct);
  }

  //* Average hit: a hit crits with chance p = affinity (0..100%), so (1 - p) * normal + p * crit
  //* Exact even with buffs that only work on crits (BuffApp::OnCrit), since the crit hit already has them
  constexpr double average_hit(double normal, double crit, double aff)
  {
    const double p = std::clamp(pct(aff), 0.0, 1.0);
    return (1 - p) * normal + p * crit;
  }

  //* Normal = x1, Crit = x(1 + 0.25 + crit dmg), Average = crit_factor
  constexpr double crit_mult(CritMode mode, double aff, double crit_dmg_pct, double crit_dmg_buffs_pct)
  {
    switch (mode)
    {
    case CritMode::Normal:
      return 1.0;
    case CritMode::Crit:
      return 1 + CRIT_BONUS + pct(crit_dmg_pct) + crit_dmg_buffs_pct;
    default:
      return crit_factor(aff, crit_dmg_pct, crit_dmg_buffs_pct);
    }
  }

  // ---------- Damage ----------

  inline double physical_atk(
      int ad, double aff, const BuffSet &b, double crit_dmg_pct, int hzv_weapon, CritMode mode = CritMode::Average)
  {
    return ad *
            crit_mult(mode, aff, crit_dmg_pct, b.getBuff(BuffType::Physical_Crit)) *
            (1 + b.getBuff(BuffType::External) + b.getBuff(BuffType::Physical)) *
            pct(hzv_weapon);
  }

  inline double elemental_atk(int elem, double aff, const BuffSet &b, double crit_dmg_pct, int hzv_elem,
                              CritMode mode = CritMode::Average)
  {
    return elem *
            crit_mult(mode, aff, crit_dmg_pct, b.getBuff(BuffType::Elemental_Crit)) *
            (1 + b.getBuff(BuffType::External) + b.getBuff(BuffType::Elemental)) *
            pct(hzv_elem);
  }

  //* Damage conversion factor: (phys + elem) * MV * 0.4
  constexpr double MV_FACTOR = 0.4;

  /*
    * Both written as percentages like the rest:
    *   Global:        each one multiplies the final damage (elem spec, buddies): x1.25 x 1.05
    *   Global_Bucket: they add up into one multiplier (Spirit Gauge, Midori's drop stacks, insights): x(1 + 0.20 + 0.10)
  */
  inline double skill_dmg(double phys, double elem, double mv, const BuffSet &b)
  {
    return (phys + elem) * pct(mv) * MV_FACTOR * b.getBuff(BuffType::Global) * b.getBuff(BuffType::Global_Bucket);
  }
}

#endif
