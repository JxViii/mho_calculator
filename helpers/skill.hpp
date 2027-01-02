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
  Haze,
  Reload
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
  Gauge _gauge;
  std::vector<DmgType> _types;
  int _max_repeats = 1; //* 1 = a normal attack, one hit per pick
  bool _fixed = false;  //* true = fixed damage: ignores the part's hitzones, always HZV 100/100

public:
  Attack(const std::string &name, float mv, const std::vector<DmgType> &types = {DmgType::Default}, Gauge gauge = Gauge::None);
  Attack(const std::string &name, float mv, Gauge gauge);

  //* For attacks you fire many times in a row: when you pick it, the menu asks how many times (1 to max)
  //*   Attack("Wyvernheart", 22.0f, {DmgType::Combo}).repeatable(70) -> asks 1 to 70
  Attack &repeatable(int max_repeats);

  //* Fixed damage: the hit ignores the hitzones of the part it hits and always counts as HZV 100/100
  //* Stats, buffs and crits still apply like on any other hit
  //*   Attack("Sticky Ammo", 87.0f, {DmgType::Rupture}).setFixed() -> same damage on any part
  Attack &setFixed();

  // Getters
  const std::string &getName() const;
  float getMv() const;
  Gauge getGauge() const;
  const std::vector<DmgType> &getTypes() const;
  bool hasType(DmgType type) const;
  bool isFixed() const;
  int getMaxRepeats() const;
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