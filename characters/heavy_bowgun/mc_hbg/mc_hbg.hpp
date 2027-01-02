#ifndef MC_HBG_HPP
#define MC_HBG_HPP

#include "characters/character.hpp"

#include <vector>

/*
 * Fated Adventurer (MC) with the Heavy Bowgun, Classic moveset
 * No weapon mechanic yet (ammo and reloads don't change the damage) -> the weapon slot stays empty
 * Exclusive trait: can use multiple weapons, nothing for the damage -> the trait slot stays empty
 */
class Mc_hbg : public Character
{
public:
  Mc_hbg() : Character("MC HBG", 25, 5.4, 0.0)
  {
    addInsight(&reinforced_rifling);
    addInsight(&veteran_gunner);
  }

  //* Data
  const std::vector<Skill> &skills() const override;
  const std::vector<Visage> &visages() const override;
  const std::vector<ArmorSet> &armorSets() const override;
  float corePassive(const Stats &s) const override;

private:
  Insight reinforced_rifling{"Reinforced Rifling", 30, 
    {
      Buff(50, Global).onlyAttack("Normal Ammo"),
      Buff(60, Global).onlyAttack("Spread Ammo")
    }
  };

  Insight veteran_gunner{"Veteran Gunner", 30,
    {Buff(30, Global).onlySkill("Special Ammo")}
  };

  Insight soother{"Soother", 30,
    {Buff(15, Global, SkillType::Skill)}
  };

};

#endif // MC_HBG_HPP
