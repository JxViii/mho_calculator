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
  !  every *_per value is a percentage (10 = 10%)
  */

  // ---------- Constants ----------

  constexpr double CRIT_BONUS = 0.25;      //* base crit: +25%
  constexpr double APEX_BASE = 0.30;       //* apex base: +30% dmg
  constexpr double APEX_PER_LEVEL = 0.001; //* +0.1% per apex level after 1
  constexpr int DEFAULT_HZV_WEAPON = 100;  //* physical hitzone, 1:1 (no monster yet)
  constexpr int DEFAULT_HZV_ELEM = 100;    //* elemental hitzone, 1:1 (no monster yet)

  // ---------- Inputs ----------

  //* Damage buffs shared by the physical and elemental parts
  struct Buffs
  {
    double food_per = 0.0;
    int apx_lvl = 0;
    double core_passive_per = 0.0;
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
    return 1 + pct(b.food_per) + pct(b.core_passive_per) + apex_bonus(b.apx_lvl);
  }

  //* Average crit multiplier: (1 - p) * 1 + p * (1 + 0.25 + crit dmg)
  constexpr double crit_factor(double aff, double crit_dmg_per)
  {
    const double p = std::min(pct(aff), 1.0); //* aff > 100% can't crit more than always
    return 1 + p * (CRIT_BONUS + pct(crit_dmg_per));
  }

  // ---------- Damage ----------

  constexpr double physical_atk(int ad, double aff, const Buffs &b, double crit_dmg_per, int hzv_weapon)
  {
    return ad * crit_factor(aff, crit_dmg_per) * ext_buffs(b) * pct(hzv_weapon);
  }

  constexpr double elemental_atk(int elem, double aff, double elem_per, const Buffs &b, double crit_dmg_per, int hzv_elem)
  {
    return elem * crit_factor(aff, crit_dmg_per) * (ext_buffs(b) + pct(elem_per)) * pct(hzv_elem);
  }

  //* (phys + elem) * Motion Value %
  constexpr double skill_dmg(double phys, double elem, double mv)
  {
    return (phys + elem) * pct(mv);
  }
}

#endif
