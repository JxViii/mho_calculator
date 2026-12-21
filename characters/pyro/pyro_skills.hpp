#ifndef PYRO_SKILLS_HPP
#define PYRO_SKILLS_HPP

#include "../../helpers/skill.hpp"

#include <vector>

//! Pyro moveset (Classic). Every mv is the Motion Value in % (26.4% -> 26.4f)
//* Usage: pyro::CHARGED_SLASH.attack("Charged Slash III").getMv()
namespace pyro
{
  //* Pyro's real motion values are whole numbers x 1.0.
  constexpr float MV_SCALE = 1.0f;

  //* Basic Attack | Adventure: Attack
  inline const Skill CHARGED_SLASH("Charged Slash", {
    // Chain Slash
    Attack("Charged Slash I", 79 * MV_SCALE),
    Attack("Charged Slash II", 126 * MV_SCALE),
    Attack("Charged Slash III", 180 * MV_SCALE),
    //Strong Charged Slash
    Attack("Strong Charged Slash I", 134 * MV_SCALE),
    Attack("Strong Charged Slash II", 181 * MV_SCALE),
    Attack("Strong Charged Slash III", 215 * MV_SCALE),
    //True Charged Slash
    Attack("True Charged Slash I", 221 * MV_SCALE),
    Attack("True Charged Slash II", 320 * MV_SCALE),
    Attack("True Charged Slash III", 372 * MV_SCALE),
    //True Charged Slash (Power)
    Attack("True Charged Slash (Power) I", 215 * MV_SCALE),
    Attack("True Charged Slash (Power) II", 314 * MV_SCALE),
    Attack("True Charged Slash (Power) III", 395 * MV_SCALE),
    
  }, SkillType::Skill); //* basic attacks count as skills for Skill Boost

  //* Evade | Adventure: React
  inline const Skill EVADE("Evade", {
    // Rising Dragon Slash
    Attack("Rising Dragon Slash I", 60 * MV_SCALE),
    Attack("Rising Dragon Slash II", 128 * MV_SCALE),
    Attack("Rising Dragon Slash III", 183 * MV_SCALE),
  });

  //* Skill 1 | Adventure: React
  inline const Skill HEAT_TACKLE("Heat Tackle", {
    // Heat Tackle
    Attack("Heat Tackle", 102 * MV_SCALE),
  }, SkillType::Skill);

  //* Skill 2 | Adventure: Attack
  inline const Skill RECKLESS_CHARGE_SLASH("Reckless Charge Slash", {
    // Reckless Charge Slash
    Attack("Forward Charge", 52 * MV_SCALE),
    //Raging Leaping Slash
    Attack("Raging Leaping Slash", 185 * MV_SCALE),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  inline const Skill FORTIFYING_SLASH("Fortifying Slash", {
    // Fortifying Slash
    Attack("Fortifying Slash", 306 * MV_SCALE),
    //True Fortifying Slash
    Attack("True Fortifying Slash", 509 * MV_SCALE),    
  }, SkillType::Skill);

  //* Ultimate
  inline const Skill BLAZING_FURY("Blazing Fury", {
    Attack("Blazing Fury I", 105.8 * MV_SCALE),
    Attack("Blazing Fury II", 171 * MV_SCALE),
  }, SkillType::Ultimate);

  //* Ultimate Info
  constexpr int ULT_MAX_ENERGY = 95;
  constexpr int ULT_INITIAL_ENERGY = 15;
  constexpr int ULT_COOLDOWN_S = 39*0.9; // Proof of mastery: Seasonal Master I reduce el cd en 10%

  //* All skills, to iterate over them
  inline const std::vector<Skill> ALL = {
    CHARGED_SLASH, EVADE, HEAT_TACKLE, RECKLESS_CHARGE_SLASH, FORTIFYING_SLASH, BLAZING_FURY,
  };
}

#endif
