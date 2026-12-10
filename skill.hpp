#ifndef SKILL_HPP
#define SKILL_HPP

#include <string>
#include <vector>

class Attack
{
private:
  std::string _name;
  float _mv;
  float _buff;

public:
  // _buff es opcional
  Attack(const std::string &name, float mv, float buff = 0.0f);

  // Getters
  const std::string &getName() const;
  float getMv() const;
  float getBuff() const;
};

class Skill
{
private:
  std::string _name;
  std::vector<Attack> _skills;

public:
  // Constructores
  Skill();
  Skill(const std::string &name, const std::vector<Attack> &skills);

  // Getters
  const std::string &getName() const;
  const std::vector<Attack> &getSkills() const;

  // Busca un ataque por nombre. Lanza std::out_of_range si no existe
  const Attack &attack(const std::string &name) const;
};

#endif