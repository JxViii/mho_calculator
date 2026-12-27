#ifndef MC_LS_SKILLS_HPP
#define MC_LS_SKILLS_HPP

#include "helpers/skill.hpp"

#include <vector>

//TODO: Choose between the 3 types for MC?

//! MC Long Sword moveset (Classic).
namespace mc_ls
{

  //* Basic Attack | Adventure: Attack
  inline const Skill CHAIN_SLASH("Chain Slash", {
    // Chain Slash
    Attack("Chain Slash I", 23.0f),
    Attack("Chain Slash II", 13.0f),
    Attack("Chain Slash III", 20.0f),
    Attack("Chain Slash IV", 28.0f),
    Attack("Chain Slash V", 39.0f),
    // Sidestep Slash
    Attack("Sidestep Slash", 21.0f),
  }, SkillType::Skill);

  //* Evade | Adventure: React
  inline const Skill EVADE("Evade", {
    // Reverse Slash
    Attack("Reverse Slash", 46.0f),
  }, SkillType::Skill);

  //* Skill 1 | Adventure: Attack
  inline const Skill SPIRIT_SLASH("Spirit Slash", {
    // Spirit Slash
    Attack("Gauge Up", 0.0f, Gauge::Up),
    Attack("Gauge Down", 0.0f, Gauge::Down),
    Attack("Spirit Slash I", 44.0f),
    Attack("Spirit Slash II", 49.0f),
    Attack("Spirit Slash III", 142.0f, Gauge::Up),
    // Spirit Step Slash
    Attack("Spirit Step Slash", 42.0f),
  }, SkillType::Skill);

  inline const Skill HIDDEN_VALUES("Spirit Release", {
    Attack("Spirit Slash Rupture", 26.0f, {DmgType::Rupture})
  }, SkillType::Basic);

  //* Skill 2 | Adventure: React
  inline const Skill IAI_SLASH("Iai Slash", {
    // Foresight Slash
    Attack("Foresight Slash", 34.0f),
    Attack("Parry Foresight Slash", 34.0f, {DmgType::Parry}),
    Attack("Spirit Roundslash", 74.0f, Gauge::Up),
    // Iai Spirit Slash
    Attack("Iai Stance (mandatory)", 0.0f, {DmgType::Seathe}), //! This is the base position, always start with this
    Attack("Iai Spirit Slash - Parry", 0.0f, {DmgType::Parry}, Gauge::Up),
    Attack("Iai Spirit Slash", 19.0f),
    Attack("Iai Spirit Slash - Rupture", 104.0f, {DmgType::Rupture}),
    // Iai Slash
    Attack("Iai Slash - First Hit", 18.0f),
    Attack("Iai Slash - Second Hit", 12.0f),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  inline const Skill SPIRIT_THRUST("Spirit Thrust", {
    // Spirit Helm Breaker - Sever
    Attack("Spirit Thrust", 26.0f, Gauge::Down),
    Attack("Spirit Helm Breaker - Rupture I", 133.0f  , {DmgType::Airborne, DmgType::Rupture}),
    Attack("Spirit Helm Breaker - Rupture II", 203.0f , {DmgType::Airborne, DmgType::Rupture}),
    Attack("Spirit Helm Breaker - Rupture III", 364.0f, {DmgType::Airborne, DmgType::Rupture}),
    Attack("Spirit Armor - Parry", 0.0f, {DmgType::Parry}, Gauge::Up),
    Attack("Spirit Armor Cleave", 10.0f, Gauge::Down),
    Attack("Spirit Armor Cleave - Rupture", 259.0f, {DmgType::Rupture}),
  }, SkillType::Skill);

  //TODO: Check if parry buffs apply to the first hit or not

  //TODO: Ultimate (name, motion values and energy info)

  //* All skills, to iterate over them
  inline const std::vector<Skill> ALL = {
    CHAIN_SLASH, EVADE, SPIRIT_SLASH, HIDDEN_VALUES, IAI_SLASH, SPIRIT_THRUST,
  };
}

#endif // MC_LS_SKILLS_HPP
