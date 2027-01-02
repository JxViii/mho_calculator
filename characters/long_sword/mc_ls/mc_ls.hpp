#ifndef MC_LS_HPP
#define MC_LS_HPP

#include "weapons/long_sword/long_sword.hpp"
#include "characters/long_sword/mc_ls/mc_ls_insights.hpp"

#include <vector>

/*
 * Fated Adventurer (MC) with the Long Sword, Classic moveset
 * Gets the Spirit Gauge from LongSwordCharacter
 * Exclusive trait: can use multiple weapons, nothing for the damage -> the trait slot stays empty
 */
class Mc_ls : public LongSwordCharacter
{
public:
  Mc_ls() : LongSwordCharacter("MC LS", 25, 5.4, 0.0)
  {
    // addInsight(&_iai_humility);
    // addInsight(&_lingering_spirit);
  }

  //* Data
  const std::vector<Skill> &skills() const override;
  const std::vector<Visage> &visages() const override;
  const std::vector<ArmorSet> &armorSets() const override;
  float corePassive(const Stats &s) const override;

private:
  //* Insights: Insight("Name", cost, {buffs})

  Insight _iai_humility{"Iai Technique: Humility", 30, {
      Buff(30, Global_Bucket).onlyAttack("Iai Slash"),
      Buff(30, Global_Bucket).onlyAttack("Iai Spirit Slash"),
  }, "30\% total damage on Iai Slash and Iai Spirit Slash"};

  LingeringSpirit _lingering_spirit{"Lingering Spirit", 30, "10\% | 20\% | 40\% damage increase depending on the color of the Spirit Gauge", gauge};

  //TODO: We have to talk about rupture damage xd
  // SpiritRelease _spirit_release("Spirit Release", 30,);
};

#endif // MC_LS_HPP
