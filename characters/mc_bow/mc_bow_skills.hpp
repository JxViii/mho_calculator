#ifndef MC_BOW_SKILLS_HPP
#define MC_BOW_SKILLS_HPP

#include "../../helpers/skill.hpp"

#include <vector>

namespace mc_bow

//TODO: Muchos de los ataques son multiples flechas asi que hay que multiplicar por el numero de flechas
{
  //* Basic Attack | Adventure: Attack
  inline const Skill RAPID_FIRE("Rapid Fire", {
    // Rapid Fire
    Attack("Rapid Fire I", 8.0f),
    Attack("Rapid Fire II", 20.0f),
    Attack("Rapid Fire III", 36.0f),
    Attack("Rapid Fire IV", 42.0f),
    // Charged Shot
    Attack("Charged Shot I", 8.0f),
    Attack("Charged Shot II", 20.0f),
    Attack("Charged Shot III", 36.0f),
    Attack("Charged Shot IV", 42.0f),
  }, SkillType::Skill); //* basic attacks count as skills for Skill Boost

  //* Evade | Adventure: React
  inline const Skill EVADE("Evade", {
    // Piercing Shot
    Attack("Piercing Shot", 55.0f),
  });

  //* Skill 1 | Adventure: Attack
  inline const Skill SLIDE_SHOT("Slide Shot", {
    // Slide Shot
    Attack("Slide Shot I", 12.0f),
    Attack("Slide Shot II", 28.0f),
    Attack("Slide Shot III", 48.0f),
    Attack("Slide Shot IV", 54.0f),

  }, SkillType::Skill);
  //* Skill 2 | Adventure: Attack
  inline const Skill POWER_SHOT("Power Shot", {
    Attack("Power Shot I", 36.0f),
    Attack("Power Shot II", 56.0f),
    Attack("Power Shot III", 80.0f),
    Attack("Power Shot IV", 114.0f),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  inline const Skill ARC_SHOT("Arc Shot", {
    // Arc Shot
    Attack("Arc Shot I", 50.0f),
    Attack("Arc Shot II", 140.0f),
    Attack("Arc Shot III", 270.0f),
    Attack("Arc Shot IV", 360.0f),
    // Dragon Barrage: Rain
    Attack("Dragon Barrage: Arrow Rain", 220.0f),
    Attack("Dragon Barrage: Rain - Finale", 105.0f),
  }, SkillType::Skill);

  //* Ultimate (Assault)
  inline const Skill EXPLOSIVE_SHOT_SPIKES("Explosive Shot: Spikes", {
    Attack("Explosive Shot: Spikes", 35.0f),
  }, SkillType::Ultimate);

  //* Ultimate Info
  constexpr int ULT_MAX_ENERGY = 100;
  constexpr int ULT_INITIAL_ENERGY = 20;
  constexpr int ULT_COOLDOWN_S = 33*0.9; // Proof of mastery: Seasonal Master I reduce el cd en 10%

  //* All skills, to iterate over them
  inline const std::vector<Skill> ALL = {
    RAPID_FIRE, EVADE, SLIDE_SHOT, POWER_SHOT, ARC_SHOT, EXPLOSIVE_SHOT_SPIKES,
  };
}
#endif // MC_BOW_SKILLS_HPP