#include "skill.hpp"

#include <algorithm>
#include <stdexcept>

// ---------- Attack ----------

// Constructores
Attack::Attack(const std::string &name, float mv, const std::vector<DmgType> &types, Gauge gauge)
    : _name(name), _mv(mv), _gauge(gauge), _types(types)
{
  if (_types.empty())
    _types.push_back(DmgType::Default);
}

Attack::Attack(const std::string &name, float mv, Gauge gauge)
    : Attack(name, mv, {DmgType::Default}, gauge)
{
}

Attack &Attack::repeatable(int max_repeats)
{
  _max_repeats = std::max(1, max_repeats); //* at least 1: every attack can be hit once
  return *this;
}

Attack &Attack::setFixed()
{
  _fixed = true;
  return *this;
}

// Getters
const std::string &Attack::getName() const { return _name; }
float Attack::getMv() const { return _mv; }
Gauge Attack::getGauge() const { return _gauge; }
const std::vector<DmgType> &Attack::getTypes() const { return _types; }
bool Attack::isFixed() const { return _fixed; }
int Attack::getMaxRepeats() const { return _max_repeats; }

bool Attack::hasType(DmgType type) const
{
  return std::find(_types.begin(), _types.end(), type) != _types.end();
}

// ---------- Skill ----------

// Constructores
Skill::Skill() : _name(), _skills(), _type(SkillType::Basic) {}

Skill::Skill(const std::string &name, const std::vector<Attack> &skills, SkillType type)
    : _name(name), _skills(skills), _type(type)
{
}

// Getters
const std::string &Skill::getName() const { return _name; }
const std::vector<Attack> &Skill::getSkills() const { return _skills; }
SkillType Skill::getType() const { return _type; }

// Busca un ataque por nombre. Lanza std::out_of_range si no existe
const Attack &Skill::attack(const std::string &name) const
{
  for (const Attack &a : _skills)
    if (a.getName() == name)
      return a;

  throw std::out_of_range("Skill \"" + _name + "\" has no attack named \"" + name + "\"");
}
