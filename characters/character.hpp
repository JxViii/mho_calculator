#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include <vector>

#include "helpers/skill.hpp"
#include "helpers/stats.hpp"
#include "helpers/buff.hpp"
#include "visages/visage.hpp"
#include "armorSkills/armor_set.hpp"

class Character
{
private:
  std::string _name;
  double _elem_spec;
  double _skill_boost;
  double _ult_bonus; //* This one is kinda dead because the MV of the characters apply it in our files xd

public:
  Character(const std::string &name, double elem_spec, double skill_boost, double ult_bonus);
  virtual ~Character() {}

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

  //* The character's own buffs, built from the variables above (BuffSet keeps the ones that apply to each hit):
  //*   elem spec on every hit, Skill Boost only on skills, ultimate % only on ultimates
  std::vector<Buff> buffs() const;

  //* Buffs from the character's CURRENT state, for the next hit: the weapon (Spirit Gauge...), then the trait
  void addHitBuffs(std::vector<Buff> &buffs) const;

  //* Changes in states for the next hit: the weapon first (-> Spirit Gauge on ls), then the trait
  void nextHit(const Attack &a);

  //* plain reset on the combo
  void reset();

  //! xd
  //* One line for the menu, e.g. "Spirit Gauge: red (x1.2) | Drop stacks: 2/3"
  std::string status() const;

protected:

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
