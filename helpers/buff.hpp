#ifndef BUFF_HPP
#define BUFF_HPP

#include <vector>
#include <optional>

#include "helpers/skill.hpp" //* SkillType, DmgType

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

//* When a buff applies 
enum class BuffApp 
{
  Static,   
  OnHit,    //* hits that match DmgType or SkillType
  Triggered, //* turns on with the first matching hit (that hit already gets it) and stays on for the rest of the combo
             //* e.g. "after triggering rupture damage, fire +10%"
  Next,      //* turns on with the first matching hit, but only the hits AFTER it get it
             //* e.g. "hitting a weak point gives fire +24%"
  OnCrit     //* only on hits that crit (and match the condition, if it has one)
             //* e.g. Critical Element: "elemental damage +15% when landing critical hits"
  //* We dont take into account seconds yet xd
};

/*
 ### Example of usage
 *   Buff(5, External) -> Static: every hit
 *   Buff(10, External, DmgType::Airborne) -> OnHit: only airborne hits
 *   Buff(5.4, External, SkillType::Skill) -> OnHit: only skills
 *   Buff(10, Elemental, DmgType::Rupture, BuffApp::Triggered) -> the first rupture hit and every hit after it
 *   Buff(24, Elemental, DmgType::Default, BuffApp::Next)      -> every hit after the first hit that deals damage
 */
class Buff
{
private:
  float _value;
  BuffType _type;
  BuffApp _timing = BuffApp::Static;
  std::optional<SkillType> _skill;
  std::optional<DmgType> _dmg; 
  bool _active = false; //* Triggered: has a matching hit happened yet in this combo

public:
  Buff(float value, BuffType type)
      : _value(value), _type(type) {}
  //* No condition, only a timing: Buff(15, Elemental, BuffApp::OnCrit)
  Buff(float value, BuffType type, BuffApp timing)
      : _value(value), _type(type), _timing(timing) {}
  Buff(float value, BuffType type, SkillType skill, BuffApp timing = BuffApp::OnHit)
      : _value(value), _type(type), _timing(timing), _skill(skill) {}
  Buff(float value, BuffType type, DmgType dmg, BuffApp timing = BuffApp::OnHit)
      : _value(value), _type(type), _timing(timing), _dmg(dmg) {}

  // Getters
  float getValue() const { return _value; }
  BuffType getType() const { return _type; }
  BuffApp getTiming() const { return _timing; }
  std::optional<SkillType> getSkill() const { return _skill; }
  std::optional<DmgType> getDmg() const { return _dmg; }
  bool isActive() const { return _active; }

  //* Does this hit meet the condition (the skill type and/or damage type it asks for)
  //* DmgType::Default means "any hit that deals damage": Rupture, Airborne... all count, 0 damage entries don't
  bool matches(const Attack &attack, SkillType skill) const;
  //* Does this buff boost this hit (Static: always, OnHit: if it matches,
  //* Triggered: if it's already on or this hit turns it on, Next: only if it's already on)
  //* `crit`: is this hit a crit (only OnCrit buffs care)
  bool appliesTo(const Attack &attack, SkillType skill, bool crit) const;
  //* After a hit: a Triggered / Next buff stays on for the next hits if this hit matched
  //TODO: Test this out
  void nextHit(const Attack &attack, SkillType skill);
  void reset() { _active = false; }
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
  //* Sorts the buffs by BuffType, keeping only the ones that apply to this hit (Buff::appliesTo):
  //* Static always, OnHit if the hit matches, Triggered if it's already on or this hit matches
  //* `crit`: build it for a crit (OnCrit buffs count) or for a normal hit (they don't)
  BuffSet(const std::vector<Buff> &buffs, const Attack &attack, SkillType skill, bool crit);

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