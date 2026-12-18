#ifndef DAMAGE_HPP
#define DAMAGE_HPP

#include <algorithm>

namespace mhoMath
{
  /*
  ! damage = (phys + elem) * MV * 0.4 * elem spec * weapon mod * global mult
  ? phys = physAtk * crit * (1 + dmg% + phys dmg% + visage phys buffs) * hzv_weapon / 100
  ? elem = elemAtk * crit * (1 + dmg% + elem dmg% + elemental buffs) * hzv_elem / 100
  * crit: Normal = x1, Crit = x(1 + 0.25 + crit dmg), Average = weighted by affinity
  ! every *_pct value is a percentage (10 = 10%)
  */

  // ---------- Constants ----------

  constexpr double CRIT_BONUS = 0.25;      //* base crit: +25%
  constexpr double APEX_BASE = 0.20;       //* apex level 1 dmg bonus
  constexpr double APEX_PER_LEVEL = 0.001; //* +0.1% per apex level after 1
  constexpr int DEFAULT_HZV_WEAPON = 100;  //* physical hitzone, 1:1 (no monster yet)
  constexpr int DEFAULT_HZV_ELEM = 100;    //* elemental hitzone, 1:1 (no monster yet)

  // ---------- Inputs ----------

  //* Damage buffs shared by the physical and elemental parts
  struct Buffs
  {
    double food_pct = 0.0;
    int apx_lvl = 0;                   //* Apex Traveler level (0 = none)
    double core_passive_pct = 0.0;     //* character core passive, dmg bucket
    double buddy_dmg_pct = 0.0;        //* buddy dmg buff (external)
    double buddy_core_pct = 0.0;       //* buddy core passive, elemental only (like elem dmg%)
    double phys_pct = 0.0;             //* physical dmg% (stats + visage), physical only
    double visage_core_phy_pct = 0.0;  //* visage core physical buff, physical only
    double visage_core_elem_pct = 0.0; //* visage core elemental buff, elemental only
    double move_bonus_pct = 0.0;       //* engraving bonus for this kind of move (Skill Boost / ultimate), dmg bucket
    double gauge_stack_pct = 0.0;      //* Midori only: +5% per gauge level lost (max 3 stacks), global multiplier
    double armor_dmg_pct = 0.0;        //* Sum of dmg% gotten by armor skills
    double armor_elem_pct = 0.0;       //* Sum of elem dmg% gotten by armor skills (only applicable for conditional ones, ie )
  };

  //* Hitzone values of the part being hit (100 = 1:1)
  struct Hzv
  {
    int weapon = DEFAULT_HZV_WEAPON; //* physical (weapon type)
    int elem = DEFAULT_HZV_ELEM;     //* element type
  };

  // ---------- Helpers ----------

  constexpr double pct(double x) { return x / 100.0; }

  //* Apex 0 = no bonus, otherwise APEX_BASE + APEX_PER_LEVEL * (level - 1)
  constexpr double apex_bonus(int apx_lvl)
  {
    return apx_lvl > 0 ? APEX_BASE + APEX_PER_LEVEL * (apx_lvl - 1) : 0.0;
  }

  //* Dmg% bucket shared by both parts: 1 + food + core passive + buddy dmg + move bonus + apex
  constexpr double ext_buffs(const Buffs &b)
  {
    return 1 +
           pct(b.food_pct) +
           pct(b.core_passive_pct) +
           pct(b.buddy_dmg_pct) +
           pct(b.move_bonus_pct) +
           apex_bonus(b.apx_lvl) +
           pct(b.armor_dmg_pct);
  }

  //* Which hit to compute: no crit, a guaranteed crit, or the average weighted by affinity
  enum class CritMode
  {
    Normal,
    Crit,
    Average
  };

  //* Average crit multiplier: (1 - p) * 1 + p * (1 + 0.25 + crit dmg)
  constexpr double crit_factor(double aff, double crit_dmg_pct)
  {
    const double p = std::clamp(pct(aff), 0.0, 1.0); //* aff > 100% can't crit more than always
    return 1 + p * (CRIT_BONUS + pct(crit_dmg_pct));
  }

  //* Normal = x1, Crit = x(1 + 0.25 + crit dmg), Average = crit_factor
  constexpr double crit_mult(CritMode mode, double aff, double crit_dmg_pct)
  {
    switch (mode)
    {
    case CritMode::Normal:
      return 1.0;
    case CritMode::Crit:
      return 1 + CRIT_BONUS + pct(crit_dmg_pct);
    default:
      return crit_factor(aff, crit_dmg_pct);
    }
  }

  // ---------- Damage ----------

  constexpr double physical_atk(int ad, double aff, const Buffs &b, double crit_dmg_pct, int hzv_weapon,
                                CritMode mode = CritMode::Average)
  {
    //* physical dmg% and visage physical buffs only apply here
    return ad * crit_mult(mode, aff, crit_dmg_pct) * (ext_buffs(b) + pct(b.phys_pct) + pct(b.visage_core_phy_pct)) * pct(hzv_weapon);
  }

  constexpr double elemental_atk(int elem, double aff, double elem_pct, const Buffs &b, double crit_dmg_pct, int hzv_elem,
                                 CritMode mode = CritMode::Average)
  {
    //* buddy core passive and visage core elemental buff are elemental buffs, so they only apply here
    return elem * crit_mult(mode, aff, crit_dmg_pct) * (ext_buffs(b) + pct(elem_pct) + pct(b.buddy_core_pct) + pct(b.visage_core_elem_pct) + pct(b.armor_elem_pct)) * pct(hzv_elem);
  }

  constexpr double SPIRIT_GAUGE_MULT[] = {1.00, 1.05, 1.10, 1.20};
  constexpr int SPIRIT_GAUGE_MAX = 3;

  constexpr double spirit_gauge_mult(int level)
  {
    return SPIRIT_GAUGE_MULT[std::clamp(level, 0, SPIRIT_GAUGE_MAX)];
  }

  //* Gauge drop stacks (Midori only): global multiplier on the whole hit, 1 + 5% per stack (e.g. 2 stacks = x1.10)
  constexpr double gauge_drop_mult(double stack_pct)
  {
    return 1 + pct(stack_pct);
  }

  //* Damage conversion factor: (phys + elem) * MV * 0.4
  //* (Game8's tested MV / 2 split would be 0.5; 0.4 matches in-game damage better)
  constexpr double MV_FACTOR = 0.4;

  //* Each multiplier applies to the whole hit:
  //*   elem_spec   Elemental Specialization (1.0 = none, 1.35 = x1.35)
  //*   weapon_mod  Spirit Gauge (1.05 white, 1.10 yellow, 1.20 red)
  //*   global_mult Midori's gauge drop stacks (x1.05 per stack)
  constexpr double skill_dmg(double phys, double elem, double mv, double elem_spec = 1.0, double weapon_mod = 1.0,
                             double global_mult = 1.0)
  {
    return (phys + elem) * pct(mv) * MV_FACTOR * elem_spec * weapon_mod * global_mult;
  }
}

#endif
