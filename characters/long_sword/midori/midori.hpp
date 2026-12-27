#ifndef MIDORI_HPP
#define MIDORI_HPP

#include "weapons/long_sword/long_sword.hpp"

#include <string>
#include <vector>

/*
 * Midori (long sword): gets the Spirit Gauge from LongSwordCharacter
 * Exclusive trait: +5% global dmg per gauge level lost, max 3 stacks
 *   A drop doesn't help right away: it waits as "pending" until the next hit that deals damage,
 *   that hit activates it, and the hits after it get the bonus (see midori.md)
 */
class Midori : public LongSwordCharacter
{
public:
  static constexpr double DROP_BONUS = 5; //* +5% per stack into the global bucket (a percentage, like every Buff)
  static constexpr int MAX_STACKS = 3;

  Midori() : LongSwordCharacter("Midori", 35, 5.4, 0.0) {} //* elem spec 35% (x1.35), Skill Boost 5.4%, ultimate 0%

  //* Data
  const std::vector<Skill> &skills() const override;
  const std::vector<Visage> &visages() const override;
  const std::vector<ArmorSet> &armorSets() const override;
  float corePassive(const Stats &s) const override;

protected:
  //* Exclusive trait
  void traitBuffs(std::vector<Buff> &buffs) const override;
  void traitNextHit(const Attack &a) override;
  void traitReset() override;
  std::string traitStatus() const override;

private:
  int _stacks = 0;  //* boost the damage 5% per stack
  int _pending = 0; //* drops waiting for a damaging hit to activate them
};

#endif
