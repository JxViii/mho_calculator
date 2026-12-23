#ifndef BUFF_HPP
#define BUFF_HPP

#include <vector>
#include <optional>

enum BuffType
{
  Global,
  Elemental,
  Physical,
  External,
  Crit,
  Physical_Crit,
  Elemental_Crit
};

class Buff
{
private:
  float _value;
  BuffType _type;

public:
  Buff(float value, BuffType type) : _value(value), _type(type) {}
  float getValue() const { return _value; }
  BuffType getType() const { return _type; }
};

class BuffSet
{
private:
  std::vector<Buff> _external;
  std::vector<Buff> _global;
  std::vector<Buff> _elemental;
  std::vector<Buff> _physical;
  std::vector<Buff> _crit;
  std::vector<Buff> _elemental_crit;
  std::vector<Buff> _physical_crit;

public:
  BuffSet(std::vector<Buff> buffs);

  // Getters
  const std::vector<Buff> &getExternal() const;
  const std::vector<Buff> &getGlobal() const;
  const std::vector<Buff> &getElemental() const;
  const std::vector<Buff> &getPhysical() const;
  const std::vector<Buff> &getCrit() const;
  const std::vector<Buff> &getElementalCrit() const;
  const std::vector<Buff> &getPhysicalCrit() const;

  const std::vector<Buff> &getType(BuffType type) const;
  /*
    * Sum of the buffs as a fraction (10 + 5 -> 0.15)
    * @param mult - if true the buffs multiply by themselves instead of adding
  */
  double getBuff(BuffType type, bool mult = false) const;
};

#endif

/*
! LIST OF BUFFS
# Externals
  * Food
  * Apex
  * Core Passive
  * Skill Boost
  * Armor % DMG
  * Buddy Damage? (tbd)
  ! Exclusive Traits
# Physical
  * Physical %
  * Visage Physical %
  ! Visage Conditional Core?
  ! Buddy SSR passive (kojiro 40% fire rupture)
# Elemental
  * Elemental %
  ! Buddy SSR passive (kojiro 40% fire rupture)
  ! Visage Conditional Core?
  * Armor Elemental %
# Globals
  * Element Specialization
  * Spirit Gauge
  ! Exclusive Traits
*/

// struct Buffs
// {
//   Buff food;
//   Buff apx_lvl;
//   Buff core_passive;
//   Buff buddy_buff;
//   Buff buddy_core;
//   Buff physical_dmg;
//   Buff visage_core;
//   Buff skill_boost;
//   Buff exclusive_trait;
//   Buff armor_dmg;
//   Buff armor_elem;
// };