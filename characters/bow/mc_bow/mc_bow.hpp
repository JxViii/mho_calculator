#ifndef MC_BOW_HPP
#define MC_BOW_HPP

#include "characters/character.hpp"

#include <vector>

/*
 * Fated Adventurer (MC) with the Bow
 * No weapon mechanic yet -> the weapon slot stays empty
 * Exclusive trait: can use multiple weapons, nothing for the damage -> the trait slot stays empty
 */
class Mc_bow : public Character
{
public:
  Mc_bow() : Character("Mc_bow", 25, 5.4, 0.0) {} //* elem spec 25% (x1.25)

  //* Data
  const std::vector<Skill> &skills() const override;
  const std::vector<Visage> &visages() const override;
  const std::vector<ArmorSet> &armorSets() const override;
  float corePassive(const Stats &s) const override;
};

#endif
