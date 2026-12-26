#include "buff.hpp"

// ---------- Buff ----------

bool Buff::matches(const Attack &attack, SkillType skill) const
{
  if (_skill && *_skill != skill)
    return false;
  if (_dmg == DmgType::Default)
    return attack.getMv() > 0; //* Default = any hit that deals damage, whatever its types
  if (_dmg && !attack.hasType(*_dmg))
    return false;
  return true;
}

bool Buff::appliesTo(const Attack &attack, SkillType skill, bool crit) const
{
  switch (_timing)
  {
  case BuffApp::OnHit:
    return matches(attack, skill);
  case BuffApp::Triggered:
    return _active || matches(attack, skill); //* the hit that triggers it already gets it
  case BuffApp::Next:
    return _active; //* the hit that triggers it doesn't, only the ones after
  case BuffApp::OnCrit:
    return crit && matches(attack, skill);
  default: //* Static
    return true;
  }
}

void Buff::nextHit(const Attack &attack, SkillType skill)
{
  if ((_timing == BuffApp::Triggered || _timing == BuffApp::Next) && matches(attack, skill))
    _active = true;
}

// ---------- BuffSet ----------

BuffSet::BuffSet(const std::vector<Buff> &buffs, const Attack &attack, SkillType skill, bool crit)
{
  for (const Buff &buff : buffs)
  {
    if (!buff.appliesTo(attack, skill, crit))
      continue; //* this buff doesn't boost this hit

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