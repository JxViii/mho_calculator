#ifndef SKILL_HPP
#define SKILL_HPP

#include <string>
#include <vector>

//* Long Sword only
enum class Gauge
{
  None,
  Up,   //* raises it one level (none -> white -> yellow -> red)
  Down  //* lowers it one level
};

//* Just the types of damage you can deal
enum class DmgType
{
  Default,
  Rupture,
  Combo,
  Charged,
  Piercing,
  Shield,
  Airborne,
  Ferocity,
  Coating,
  Buff,
  Debuff,
  Supression,
  Parry,
  Seathe,
  Haze
};

//* Skill types
enum class SkillType
{
  Basic,   //* basic attacks, evades... (The game counts them as skills too???)
  Skill,   //* Skill 1, 2, 3
  Ultimate
};

class Attack
{
private:
  std::string _name;
  float _mv;
  float _buff;
  Gauge _gauge;
  std::vector<DmgType> _types;

public:
  Attack(const std::string &name, float mv, const std::vector<DmgType> &types = {DmgType::Default}, Gauge gauge = Gauge::None, float buff = 0.0f);
  Attack(const std::string &name, float mv, Gauge gauge, float buff = 0.0f);

  // Getters
  const std::string &getName() const;
  float getMv() const;
  float getBuff() const;
  Gauge getGauge() const;
  const std::vector<DmgType> &getTypes() const;
  bool hasType(DmgType type) const;
};

class Skill
{
private:
  std::string _name;
  std::vector<Attack> _skills;
  SkillType _type;

public:
  // Constructores
  Skill();
  Skill(const std::string &name, const std::vector<Attack> &skills, SkillType type = SkillType::Basic);

  // Getters
  const std::string &getName() const;
  const std::vector<Attack> &getSkills() const;
  SkillType getType() const;

  // Busca un ataque por nombre. Lanza std::out_of_range si no existe
  const Attack &attack(const std::string &name) const;
};

#endif