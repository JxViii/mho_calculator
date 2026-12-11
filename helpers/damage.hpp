#ifndef DAMAGE_HPP
#define DAMAGE_HPP

#include <algorithm>

namespace mhoMath
{
  /*
  !based on:
  ? phys = physAtk * (1 + 0.25 + phys crit dmg) * (1 + dmg%) * hzv_weapon / 100
  ? elem = elemAtk * (1 + 0.25 + elem crit dmg) * (1 + dmg% + elem dmg%) * hzv_elem / 100
  * Crit is averaged: (1 - p) * normal + p * crit, with p = aff / 100
  !  every *_pct value is a percentage (10 = 10%)
  */

  // ---------- Constants ----------

  constexpr double CRIT_BONUS = 0.25;      //* base crit: +25%
  constexpr double APEX_BASE = 0.20;       //* apex base: +30% dmg
  constexpr double APEX_PER_LEVEL = 0.001; //* +0.1% per apex level after 1
  constexpr int DEFAULT_HZV_WEAPON = 100;  //* physical hitzone, 1:1 (no monster yet)
  constexpr int DEFAULT_HZV_ELEM = 100;    //* elemental hitzone, 1:1 (no monster yet)

  // ---------- Inputs ----------

  //* Damage buffs shared by the physical and elemental parts
  struct Buffs
  {
    double food_pct = 0.0;
    int apx_lvl = 0;
    double core_passive_pct = 0.0;
    double buddy_dmg_pct = 0.0;        //* buddy dmg buff (external)
    double buddy_core_pct = 0.0;       //* buddy core passive, elemental only (like elem dmg%)
    double visage_phy_pct = 0.0;       //* visage physical dmg%, physical only
    double visage_core_phy_pct = 0.0;  //* visage core physical buff, physical only
    double visage_core_elem_pct = 0.0; //* visage core elemental buff, elemental only
    double move_bonus_pct = 0.0;       //* engraving bonus for this kind of move (Skill Boost / ultimate), dmg bucket
    double gauge_stack_pct = 0.0;      //* Midori: +5% per Spirit Gauge level lost (max 3 stacks), dmg bucket
  };

  //* Hitzone values of the part being hit (100 = 1:1)
  struct Hzv
  {
    int weapon = DEFAULT_HZV_WEAPON; //* physical (weapon type)
    int elem = DEFAULT_HZV_ELEM;     //* element type
  };

  // ---------- Helpers ----------

  constexpr double pct(double x) { return x / 100.0; }

  //* Apex 0 = no apex bonus, otherwise 30% + 0.1% * (level - 1)
  constexpr double apex_bonus(int apx_lvl)
  {
    return apx_lvl > 0 ? APEX_BASE + APEX_PER_LEVEL * (apx_lvl - 1) : 0.0;
  }

  //* (1 + dmg%)
  constexpr double ext_buffs(const Buffs &b)
  {
    return 1 +
           pct(b.food_pct) +
           pct(b.core_passive_pct) +
           pct(b.buddy_dmg_pct) +
           pct(b.move_bonus_pct) +
           pct(b.gauge_stack_pct) +
           apex_bonus(b.apx_lvl);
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
    //* visage physical buffs only apply here
    return ad * crit_mult(mode, aff, crit_dmg_pct) * (ext_buffs(b) + pct(b.visage_phy_pct) + pct(b.visage_core_phy_pct)) * pct(hzv_weapon);
  }

  constexpr double elemental_atk(int elem, double aff, double elem_pct, const Buffs &b, double crit_dmg_pct, int hzv_elem,
                                 CritMode mode = CritMode::Average)
  {
    //* buddy core passive and visage core elemental buff are elemental buffs, so they only apply here
    return elem * crit_mult(mode, aff, crit_dmg_pct) * (ext_buffs(b) + pct(elem_pct) + pct(b.buddy_core_pct) + pct(b.visage_core_elem_pct)) * pct(hzv_elem);
  }

  //* Spirit Gauge (Midori's weapon modifier): index = level (0 none, 1 white, 2 yellow, 3 red)
  //* white 1.05 and red 1.20 tested in game, yellow 1.10 from GameWith's Long Sword guide
  constexpr double SPIRIT_GAUGE_MULT[] = {1.00, 1.05, 1.10, 1.20};
  constexpr int SPIRIT_GAUGE_MAX = 3;

  constexpr double spirit_gauge_mult(int level)
  {
    return SPIRIT_GAUGE_MULT[std::clamp(level, 0, SPIRIT_GAUGE_MAX)];
  }

  //* The motion value is split 50/50: physical and elemental each use MV / 2 (Game8 tested formula)
  constexpr double MV_SPLIT = 2.0;

  //* (phys * MV/2) + (elem * MV/2), then * Elemental Specialization * Weapon Modifier
  //* elem_spec multiplies the whole hit (1.0 = no specialization, 1.35 = x1.35)
  //* weapon_mod multiplies the whole hit (e.g. Spirit Gauge: 1.05 white, 1.10 yellow, 1.20 red)
  constexpr double skill_dmg(double phys, double elem, double mv, double elem_spec = 1.0, double weapon_mod = 1.0)
  {
    // const double half_mv = pct(mv) / MV_SPLIT;
    return (phys + elem) * elem_spec * weapon_mod * pct(mv) * 0.4;
  }
}

#endif
