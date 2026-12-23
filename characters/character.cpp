#include "character.hpp"

// Constructor
Character::Character(const std::string &name, double elem_spec, double skill_boost, double ult_bonus)
    : _name(name), _elem_spec(elem_spec), _skill_boost(skill_boost), _ult_bonus(ult_bonus)
{
}

// Getters
const std::string &Character::name() const { return _name; }
double Character::elemSpec() const { return _elem_spec; }
double Character::skillBoost() const { return _skill_boost; }
double Character::ultBonus() const { return _ult_bonus; }

void Character::addHitBuffs(const Attack &a, SkillType t, std::vector<Buff> &buffs) const
{
  (void)a; //* Claude helped me get rid of a warning xd

  buffs.push_back(Buff(_elem_spec, BuffType::Global));

  //* Skill Boost logic
  if (t == SkillType::Skill)
    buffs.push_back(Buff(_skill_boost, BuffType::External));
  else if (t == SkillType::Ultimate)
    buffs.push_back(Buff(_ult_bonus, BuffType::External));

  weaponBuffs(buffs);
  traitBuffs(buffs);
}

void Character::nextHit(const Attack &a)
{
  weaponNextHit(a); //* first: the trait may read what the weapon just did (e.g. Midori reads if the gauge dropped)
  traitNextHit(a);
}

void Character::reset()
{
  weaponReset();
  traitReset();
}

std::string Character::status() const
{
  const std::string weapon = weaponStatus();
  const std::string trait = traitStatus();

  if (weapon.empty())
    return trait;
  if (trait.empty())
    return weapon;
  return weapon + " | " + trait;
}
