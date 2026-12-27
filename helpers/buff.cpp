#include "buff.hpp"

#include <algorithm>

// ---------- Buff ----------

//* "Iai Slash - First Hit" is named after "Iai Slash": the same name, or the same followed by a space
static bool namedAfter(const std::string &name, const std::string &base)
{
  if (name == base)
    return true;
  return name.size() > base.size() && name.compare(0, base.size(), base) == 0 && name[base.size()] == ' ';
}

Buff &Buff::onlySkill(const std::string &skill_name)
{
  _skill_name = skill_name;
  if (_timing == BuffApp::Static)
    _timing = BuffApp::OnHit; //* a name condition on a buff that applies to every hit makes no sense
  return *this;
}

Buff &Buff::onlyAttack(const std::string &attack_name)
{
  _attack_name = attack_name;
  if (_timing == BuffApp::Static)
    _timing = BuffApp::OnHit;
  return *this;
}

bool Buff::matches(const Attack &attack, const Skill &skill) const
{
  if (_skill && *_skill != skill.getType())
    return false;
  if (!_skill_name.empty() && skill.getName() != _skill_name)
    return false;
  if (!_attack_name.empty() && !namedAfter(attack.getName(), _attack_name))
    return false;
  if (_dmg == DmgType::Default)
    return attack.getMv() > 0; //* Default = any hit that deals damage, whatever its types
  if (_dmg && !attack.hasType(*_dmg))
    return false;
  return true;
}

int Buff::stacksFor(const Attack &attack, const Skill &skill, bool crit) const
{
  switch (_timing)
  {
  case BuffApp::OnHit:
    return matches(attack, skill) ? 1 : 0;
  case BuffApp::Triggered:
    //* the hit that adds a stack already gets it
    return matches(attack, skill) ? std::min(_stacks + 1, _max_stacks) : _stacks;
  case BuffApp::Next:
    return _stacks; //* the hit that adds a stack doesn't, only the ones after
  case BuffApp::OnCrit:
    return (crit && matches(attack, skill)) ? 1 : 0;
  default: //* Static
    return 1;
  }
}

bool Buff::appliesTo(const Attack &attack, const Skill &skill, bool crit) const
{
  return stacksFor(attack, skill, crit) > 0;
}

Buff Buff::stacked(int n) const
{
  const float value = (_type == BuffType::Global) ? 1 + (_value - 1) * n : _value * n;
  return Buff(value, _type);
}

void Buff::nextHit(const Attack &attack, const Skill &skill)
{
  if ((_timing == BuffApp::Triggered || _timing == BuffApp::Next) && matches(attack, skill))
    _stacks = std::min(_stacks + 1, _max_stacks);
}

// ---------- BuffSet ----------

BuffSet::BuffSet(const std::vector<Buff> &buffs, const Attack &attack, const Skill &skill, bool crit)
{
  for (const Buff &b : buffs)
  {
    const int n = b.stacksFor(attack, skill, crit);
    if (n == 0)
      continue; //* this buff doesn't boost this hit
    const Buff buff = (n == 1) ? b : b.stacked(n); //* with its stacks: +3% x 3 -> +9%

    switch (buff.getType())
    {
    case BuffType::Global:
      _global.push_back(buff);
      break;
    case BuffType::Elemental:
      _elemental.push_back(buff);
      break;
    case BuffType::Physical:
      _physical.push_back(buff);
      break;
    case BuffType::Crit:
      _crit.push_back(buff);
      break;
    case BuffType::Elemental_Crit:
      _elemental_crit.push_back(buff);
      break;
    case BuffType::Physical_Crit:
      _physical_crit.push_back(buff);
      break;
    default:
      _external.push_back(buff);
    }
  }
}

// Getters
const std::vector<Buff> &BuffSet::getExternal() const { return _external; }
const std::vector<Buff> &BuffSet::getGlobal() const { return _global; }
const std::vector<Buff> &BuffSet::getElemental() const { return _elemental; }
const std::vector<Buff> &BuffSet::getPhysical() const { return _physical; }
const std::vector<Buff> &BuffSet::getCrit() const { return _crit; }
const std::vector<Buff> &BuffSet::getElementalCrit() const { return _elemental_crit; }
const std::vector<Buff> &BuffSet::getPhysicalCrit() const { return _physical_crit; }

const std::vector<Buff> &BuffSet::getType(BuffType type) const
{
  switch (type)
  {
  case BuffType::Global:
    return _global;
  case BuffType::Elemental:
    return _elemental;
  case BuffType::Physical:
    return _physical;
  case BuffType::Crit:
    return _crit;
  case BuffType::Elemental_Crit:
    return _elemental_crit;
  case BuffType::Physical_Crit:
    return _physical_crit;
  default:
    return _external;
  }
}

double BuffSet::getBuff(BuffType type, bool mult) const
{
  double res = mult ? 1.0 : 0.0; //* 1 for a product, 0 for a sum
  if (mult)
  {
    for (Buff buff : getType(type))
    {
      res *= buff.getValue();
    }
  }
  else{
    for (Buff buff : getType(type))
    {
      res += buff.getValue();
    }
  }
  return mult ? res : res / 100.0;
}

/*
  # Previous Damage formulas buffs did something like this
  * External + Elemental, but External has the 1, so its like:
  * 1.5 + 0.25
*/