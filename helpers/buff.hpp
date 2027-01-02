#ifndef BUFF_HPP
#define BUFF_HPP

#include <vector>
#include <optional>
#include <string>

#include "helpers/skill.hpp" //* SkillType, DmgType

//* Every value is a percentage (30 = 30%), except the attack stats: those are flat points (50 = +50)
enum BuffType
{
  Global,        //* a multiplier of its own on the final damage: each one multiplies (25 and 5 -> x1.25 x 1.05)
  Global_Bucket, //* they add up into ONE multiplier on the final damage (20 + 10 -> x1.30)
  //* Stat buffs: they're added to the stats before the hit is worked out,
  //* so everything that reads the stats sees them (the core passive, the crit chance...)
  //* Not OnCrit: the stats (affinity) decide if the hit crits, so they're set before that
  Elemental_Attack, //* flat points on Elemental Attack (50 = +50)
  Physical_Attack,  //* flat points on Physical Attack (50 = +50)
  Affinity,         //* points on Affinity (5 = +5%)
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
 *   Buff(3, External, DmgType::Rupture, BuffApp::Next, 3)     -> +3% per rupture hit, up to 3 stacks (+9%), from the next hit
 *   Buff(25, Global)                                            -> x1.25 on the final damage, multiplies the other Globals
 *   Buff(30, Global_Bucket).onlyAttack("Iai Slash")             -> +30% into the global bucket, only on Iai Slash
 *   Buff(50, Physical_Attack)                                   -> +50 Physical Attack on every hit
 *   Buff(5, Affinity, DmgType::Rupture, BuffApp::Triggered)     -> +5% affinity from the first rupture hit on (core passive included)
 */
class Buff
{
private:
  float _value;
  BuffType _type;
  BuffApp _timing = BuffApp::Static;
  std::optional<SkillType> _skill;
  std::optional<DmgType> _dmg;
  std::string _skill_name;  //* condition: only the attacks of this skill (empty = any)
  std::string _attack_name; //* condition: only this attack and the hits named after it (empty = any)
  int _max_stacks = 1; //* Triggered / Next: how many times matching hits can stack it (1 = just on/off)
  int _stacks = 0;     //* Triggered / Next: how many stacks it has right now in this combo

public:
  Buff(float value, BuffType type)
      : _value(value), _type(type) {}
  Buff(float value, BuffType type, BuffApp timing, int max_stacks = 1)
      : _value(value), _type(type), _timing(timing), _max_stacks(max_stacks) {}
  Buff(float value, BuffType type, SkillType skill, BuffApp timing = BuffApp::OnHit, int max_stacks = 1)
      : _value(value), _type(type), _timing(timing), _skill(skill), _max_stacks(max_stacks) {}
  Buff(float value, BuffType type, DmgType dmg, BuffApp timing = BuffApp::OnHit, int max_stacks = 1)
      : _value(value), _type(type), _timing(timing), _dmg(dmg), _max_stacks(max_stacks) {}

  // Getters
  float getValue() const { return _value; }
  BuffType getType() const { return _type; }
  BuffApp getTiming() const { return _timing; }
  std::optional<SkillType> getSkill() const { return _skill; }
  std::optional<DmgType> getDmg() const { return _dmg; }
  bool isActive() const { return _stacks > 0; }
  int getStacks() const { return _stacks; }
  int getMaxStacks() const { return _max_stacks; }
  const std::string &getSkillName() const { return _skill_name; }
  const std::string &getAttackName() const { return _attack_name; }

  //* Name conditions. They go after the constructor and make a Static buff OnHit:
  //*   Buff(20, External).onlySkill("Spirit Slash")      -> every attack of the Spirit Slash skill
  //*   Buff(30, External).onlyAttack("Iai Slash")        -> "Iai Slash", "Iai Slash - First Hit", "Iai Slash - Second Hit"
  //*   Buff(20, External).onlyAttack("Spirit Slash III") -> only that one ("Spirit Slash I" doesn't match "Spirit Slash II")
  //* An attack matches if its name is the same, or the same followed by a space
  Buff &onlySkill(const std::string &skill_name);
  Buff &onlyAttack(const std::string &attack_name);

  //* Does this hit meet the condition (the skill type, damage type, skill name and/or attack name it asks for)
  //* DmgType::Default means "any hit that deals damage": Rupture, Airborne... all count, 0 damage entries don't
  bool matches(const Attack &attack, const Skill &skill) const;
  //* How many stacks of this buff boost this hit (0 = it doesn't apply). Static / OnHit / OnCrit: 0 or 1
  //*   Triggered: the stacks it already has + the one this hit adds (if it matches), up to max_stacks
  //*   Next: only the stacks it already has (this hit's stack counts from the next hit)
  //* `crit`: is this hit a crit (only OnCrit buffs care)
  int stacksFor(const Attack &attack, const Skill &skill, bool crit) const;
  //* Does this buff boost this hit (= stacksFor() > 0)
  bool appliesTo(const Attack &attack, const Skill &skill, bool crit) const;
  //* This buff with n stacks as one Buff: +3% x 3 stacks -> +9%. Globals the same: +5% x 3 -> +15% (x1.15)
  Buff stacked(int n) const;
  //* After a hit: a Triggered / Next buff gains a stack if this hit matched (up to max_stacks)
  void nextHit(const Attack &attack, const Skill &skill);
  void reset() { _stacks = 0; }
};

class BuffSet
{
private:
  std::vector<Buff> _external;
  std::vector<Buff> _global;
  std::vector<Buff> _global_bucket;
  std::vector<Buff> _elemental;
  std::vector<Buff> _physical;
  std::vector<Buff> _elemental_attack;
  std::vector<Buff> _physical_attack;
  std::vector<Buff> _affinity;
  std::vector<Buff> _crit;
  std::vector<Buff> _elemental_crit;
  std::vector<Buff> _physical_crit;

public:
  //* Sorts the buffs by BuffType, keeping only the ones that apply to this hit (Buff::stacksFor), each with its stacks:
  //* Static always, OnHit if the hit matches, Triggered if it's already on or this hit matches
  //* `crit`: build it for a crit (OnCrit buffs count) or for a normal hit (they don't)
  BuffSet(const std::vector<Buff> &buffs, const Attack &attack, const Skill &skill, bool crit);

  // Getters
  const std::vector<Buff> &getExternal() const;
  const std::vector<Buff> &getGlobal() const;
  const std::vector<Buff> &getGlobalBucket() const;
  const std::vector<Buff> &getElemental() const;
  const std::vector<Buff> &getPhysical() const;
  const std::vector<Buff> &getElementalAttack() const;
  const std::vector<Buff> &getPhysicalAttack() const;
  const std::vector<Buff> &getAffinity() const;
  const std::vector<Buff> &getCrit() const;
  const std::vector<Buff> &getElementalCrit() const;
  const std::vector<Buff> &getPhysicalCrit() const;

  const std::vector<Buff> &getType(BuffType type) const;
  /*
    * Global: the product of all of them (25 and 5 -> 1.25 x 1.05 = 1.3125)
    * Global_Bucket: their sum plus its own 1 (20 + 10 -> 1.30)
    * Stat buffs (Elemental_Attack, Physical_Attack, Affinity): their plain sum, in the stat's units (50 + 30 -> 80)
    * The rest: sum of the buffs as a fraction (10 + 5 -> 0.15), damage.hpp adds the 1 to their bucket
  */
  double getBuff(BuffType type) const;
};

#endif