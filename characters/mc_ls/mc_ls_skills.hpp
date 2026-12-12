#ifndef MC_LS_SKILLS_HPP
#define MC_LS_SKILLS_HPP

#include "../../helpers/skill.hpp"

#include <vector>

//! MC Long Sword moveset (Classic). Every mv is the Motion Value in % (23.0% -> 23.0f)
//* Spirit Gauge: add Gauge::Up or Gauge::Down after the mv for attacks that raise or lower it
//*   Attack("Spirit Slash III", 142.0f, Gauge::Up),
//* Leave it out (= Gauge::None) for attacks that don't change it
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
  }, SkillType::Skill); //* basic attacks count as skills for Skill Boost

  //* Evade | Adventure: React
  inline const Skill EVADE("Evade", {
    // Reverse Slash
    Attack("Reverse Slash", 46.0f),
  });

  //* Skill 1 | Adventure: Attack
  inline const Skill SPIRIT_SLASH("Spirit Slash", {
    // Spirit Slash
    Attack("Spirit Slash I", 44.0f),
    Attack("Spirit Slash II", 49.0f),
    Attack("Spirit Slash III", 142.0f, Gauge::Up), //TODO: confirm (mirrors Midori's Spirit Slash III)
    // Spirit Step Slash
    Attack("Spirit Step Slash", 42.0f),
  }, SkillType::Skill);

  //* Skill 2 | Adventure: React
  inline const Skill IAI_SLASH("Iai Slash", {
    // Foresight Slash
    Attack("Foresight Slash", 34.0f),
    Attack("Spirit Roundslash", 74.0f, Gauge::Up),
    // Iai Spirit Slash
    Attack("Iai Spirit Slash", 19.0f),
    Attack("Iai Spirit Parry", 0.0f, Gauge::Up), //* no damage, a successful parry raises the gauge 1 level
    Attack("Iai Spirit Slash - Rupture", 104.0f),
    // Iai Slash
    Attack("Iai Slash", 30.0f),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  //* Needs at least 1 gauge level. Thrust -> airborne downward slash (Helm Breaker, consumes 1 level, rupture dmg),
  //* tap again -> forward thrust (Armor Cleave, consumes 1 level, rupture dmg). The start parries attacks
  //* On hit the gauge auto-rises for a set duration (not modelled)
  //* Helm Breaker Rupture I / II / III: pick the one you get (probably depends on the gauge level), each consumes 1 level
  inline const Skill SPIRIT_THRUST("Spirit Thrust", {
    // Spirit Helm Breaker - Sever
    Attack("Spirit Thrust", 26.0f),
    Attack("Spirit Helm Breaker - Rupture I", 133.0f, Gauge::Down),
    Attack("Spirit Helm Breaker - Rupture II", 203.0f, Gauge::Down),
    Attack("Spirit Helm Breaker - Rupture III", 315.0f, Gauge::Down),
    Attack("Spirit Armor Cleave", 10.0f, Gauge::Down),
    Attack("Spirit Armor Parry", 0.0f, Gauge::Up), //* no damage, a successful parry raises the gauge 1 level
    Attack("Spirit Armor Cleave - Rupture", 259.0f),
  }, SkillType::Skill);

  //TODO: Ultimate (name, motion values and energy info)

  //* All skills, to iterate over them
  inline const std::vector<Skill> ALL = {
    CHAIN_SLASH, EVADE, SPIRIT_SLASH, IAI_SLASH, SPIRIT_THRUST,
  };
}

#endif // MC_LS_SKILLS_HPP
