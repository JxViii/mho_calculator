#ifndef MC_LS_HPP
#define MC_LS_HPP

#include "weapons/long_sword/long_sword.hpp"

#include <vector>

/*
 * Fated Adventurer (MC) with the Long Sword, Classic moveset
 * Gets the Spirit Gauge from LongSwordCharacter
 * Exclusive trait: can use multiple weapons, nothing for the damage -> the trait slot stays empty
 */
class Mc_ls : public LongSwordCharacter
{
public:
  Mc_ls() : LongSwordCharacter("MC LS", 1.25, 5.4, 0.0) {}

  //* Data
  const std::vector<Skill> &skills() const override;
  const std::vector<Visage> &visages() const override;
  const std::vector<ArmorSet> &armorSets() const override;
  float corePassive(const Stats &s) const override;
};

#endif // MC_LS_HPP
