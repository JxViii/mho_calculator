#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include <vector>

#include "helpers/skill.hpp"
#include "helpers/stats.hpp"
#include "helpers/buff.hpp"
#include "visages/visage.hpp"
#include "armorSkills/armor_set.hpp"
#include "insights/insight.hpp"

class Character
{
private:
  std::string _name;
  double _elem_spec; //* Elemental Specialization as a percentage: 25 = x1.25 total damage
  double _skill_boost;
  double _ult_bonus;
  std::vector<Insight *> _insights;

public:
  Character(const std::string &name, double elem_spec, double skill_boost, double ult_bonus);
  virtual ~Character() {}
  //* A copy would point to the original's insights, so characters can't be copied
  Character(const Character &) = delete;
  Character &operator=(const Character &) = delete;

  // Getters
  const std::string &name() const;
  double elemSpec() const;
  double skillBoost() const;
  double ultBonus() const;

  //* Basically the things each character has to fill themselves
  virtual const std::vector<Skill> &skills() const = 0;
  virtual const std::vector<Visage> &visages() const = 0;
  virtual const std::vector<ArmorSet> &armorSets() const = 0;
  virtual float corePassive(const Stats &s) const = 0;

  //* Every insight this character has, in the order addInsight() added them. Each one is on or off (Insight::setActive)
  const std::vector<Insight *> &insights() const;

  //* The character's own buffs, built from the variables above (BuffSet keeps the ones that apply to each hit):
  std::vector<Buff> buffs() const;

  //* To modify set values because of insights
  void modifier() const;

  //* Buffs from the character's CURRENT state, basically the ones that apply to the hit:
  //* the weapon, the trait, then every active insight
  void addHitBuffs(std::vector<Buff> &buffs) const;

  //* Buffs that apply to the NEXT hits, for example the ones that do not proc on hit, but instead on the other after that
  //* The weapon first, then the trait, then every active insight
  void nextHit(const Attack &a, const Skill &s);

  //* plain reset on the combo
  void reset();

  //* One line for the menu, e.g. "Spirit Gauge: red (x1.2) | Drop stacks: 2/3 | Ultimate +34% - 3"
  std::string status() const;

protected:

  /*
    ### Just to add insights to the character
    *  class Midori : public LongSwordCharacter
    * {
    * public:
    *   Midori() : LongSwordCharacter("Midori", 35, 5.4, 0.0)
    *   {
    *     addInsight(&_ult);
    *     addInsight(&_rup);
    *     addInsight(&_parry);
    *   }
    *   ...
    * private:
    *   Insight _ult{"Ultimate +34%", 3, {Buff(34, External, SkillType::Ultimate)}};
    *   Insight _rup{"Rupture stacks", 4, {Buff(3, External, DmgType::Rupture, BuffApp::Next, 3)}};
    *   ParryFocus _parry;   // a class of its own that derives from Insight, for a strange mechanic
    * };
  */
  void addInsight(Insight *insight);

  /*
    ### This one is for weapon mechanics such as the LS
    * I created this because with virtual we can overwrite
    * and if a character plays LS just by adding another
    * class we have a standarized SpiritGauge class
  */
  virtual void weaponBuffs(std::vector<Buff> & /*buffs*/) const {}
  virtual void weaponNextHit(const Attack & /*a*/) {}
  virtual void weaponReset() {}
  virtual std::string weaponStatus() const { return ""; }

  /*
    ### This is for the exclusive traits of each character
    * As we have the generalized weapon class, the
    * specialized character class can have a exclusive
    * trait of their own
  */
  virtual void traitBuffs(std::vector<Buff> & /*buffs*/) const {}
  virtual void traitNextHit(const Attack & /*a*/) {}
  virtual void traitReset() {}
  virtual std::string traitStatus() const { return ""; }
};

#endif
