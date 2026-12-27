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
const std::vector<Insight *> &Character::insights() const { return _insights; }

void Character::addInsight(Insight *insight)
{
  _insights.push_back(insight);
}

std::vector<Buff> Character::buffs() const
{
  return {
      Buff(_elem_spec, BuffType::Global),                        //* every hit (25 -> x1.25)
      Buff(_skill_boost, BuffType::External, SkillType::Skill),  //* OnHit: only skills
      Buff(_ult_bonus, BuffType::External, SkillType::Ultimate), //* OnHit: only ultimates
  };
}

void Character::modifier() const
{
  for (const Insight *insight : _insights)
    if (insight->getActive())
      insight->modifier();
}

void Character::addHitBuffs(std::vector<Buff> &buffs) const
{
  weaponBuffs(buffs);
  traitBuffs(buffs);
  for (const Insight *insight : _insights)
    if (insight->getActive())
      insight->addBuffs(buffs);
}

void Character::nextHit(const Attack &a, const Skill &s)
{
  weaponNextHit(a); //* first: the trait may read what the weapon just did (e.g. Midori reads if the gauge dropped)
  traitNextHit(a);
  for (Insight *insight : _insights)
    if (insight->getActive())
      insight->nextHit(a, s);
}

void Character::reset()
{
  weaponReset();
  traitReset();
  for (Insight *insight : _insights)
    insight->reset(); //* every one, active or not, so turning one on later starts clean
  modifier();
}

std::string Character::status() const
{
  //* weapon | trait | active insights, skipping the empty ones
  std::vector<std::string> parts = {weaponStatus(), traitStatus()};
  for (const Insight *insight : _insights)
    if (insight->getActive())
      parts.push_back(insight->status());

  std::string line;
  for (const std::string &p : parts)
    if (!p.empty())
      line += (line.empty() ? "" : " | ") + p;
  return line;
}
