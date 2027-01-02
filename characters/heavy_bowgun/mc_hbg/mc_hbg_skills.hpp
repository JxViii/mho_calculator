#ifndef MC_HBG_SKILLS_HPP
#define MC_HBG_SKILLS_HPP

#include "helpers/skill.hpp"

#include <vector>

//! MC Heavy Bowgun moveset (Classic)
namespace mc_hbg
{
  inline const Skill RELOAD("Reload", {
    Attack("Reload", 0.0f, {DmgType::Reload})
  }, SkillType::Basic); 

  //* Basic Attack | Adventure: Attack
  //* Each ammo type is one shot.
  inline const Skill SHOOT("Shoot", {
    Attack("Normal Ammo", 34.0f),
    Attack("Pierce Ammo", 45.0f, {DmgType::Piercing}),
    Attack("Spread Ammo", 40.0f),
  }, SkillType::Skill); //* basic attacks count as skills for Skill Boost (same as MC LS and MC bow)

  //* Skill 1 | Adventure: React
  //* Guard: no damage (Perfect Guard reloads the current ammo), so it isn't listed

  //* Skill 2 | Adventure: Attack
  inline const Skill SPECIAL_AMMO("Special Ammo", {
    Attack("Special Ammo - First Hit", 1.0f, {DmgType::Rupture}),
    Attack("Sticky Ammo", 87.0f, {DmgType::Rupture}).setFixed(), //* fixed: ignores hitzones (HZV 100/100)
    Attack("Cluster Bomb", 141.0f),
    Attack("Wyvern Ammo", 270.0f),
    Attack("Slicing Ammo", 135.0f, {DmgType::Rupture}),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  //* Wyvernheart: holding Basic Attack fires the rounds continuously (combo damage)
  //* repeatable(70): when you pick it, the menu asks how many rounds you shoot (1 to 70)
  inline const Skill WYVERNHEART("Wyvernheart", {
    Attack("Wyvernheart", 22.0f, {DmgType::Combo}).repeatable(70), //TODO: Check if 22% is per round
  }, SkillType::Skill);

  //TODO: Ultimate (name, motion values and energy info)

  //* All skills, to iterate over them
  inline const std::vector<Skill> ALL = {
    RELOAD, SHOOT, SPECIAL_AMMO, WYVERNHEART,
  };
}

#endif // MC_HBG_SKILLS_HPP
