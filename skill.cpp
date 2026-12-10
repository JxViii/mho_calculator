#include "skill.hpp"

#include <stdexcept>

// ---------- Attack ----------

// Constructores
Attack::Attack(const std::string &name, float mv, float buff)
    : _name(name), _mv(mv), _buff(buff)
{
}

// Getters
const std::string &Attack::getName() const { return _name; }
float Attack::getMv() const { return _mv; }
float Attack::getBuff() const { return _buff; }

// ---------- Skill ----------

// Constructores
Skill::Skill() : _name(), _skills() {}

Skill::Skill(const std::string &name, const std::vector<Attack> &skills)
    : _name(name), _skills(skills)
{
}

// Getters
const std::string &Skill::getName() const { return _name; }
const std::vector<Attack> &Skill::getSkills() const { return _skills; }

// Busca un ataque por nombre. Lanza std::out_of_range si no existe
const Attack &Skill::attack(const std::string &name) const
{
  for (const Attack &a : _skills)
    if (a.getName() == name)
      return a;

  throw std::out_of_range("Skill \"" + _name + "\" has no attack named \"" + name + "\"");
}
