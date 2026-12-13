#ifndef MIDORI_SKILLS_HPP
#define MIDORI_SKILLS_HPP

#include "../../helpers/skill.hpp"

#include <vector>

//! Midori moveset (Classic). Every mv is the Motion Value in % (26.4% -> 26.4f)
//* Spirit Gauge: add Gauge::Up or Gauge::Down after the mv for attacks that raise or lower it
//*   Attack("Spirit Slash III", 131.1f, Gauge::Up),
//* Leave it out (= Gauge::None) for attacks that don't change it
//* Usage: midori::CHAIN_SLASH.attack("Chain Slash III").getMv()
namespace midori
{
  //* Basic Attack | Adventure: Attack
  inline const Skill CHAIN_SLASH("Chain Slash", {
    // Chain Slash
    Attack("Chain Slash I", 26.4f),
    Attack("Chain Slash II", 14.9f),
    Attack("Chain Slash III", 24.1f),
    Attack("Chain Slash IV", 34.5f),
    Attack("Chain Slash V", 51.7f),
    // Sidestep Slash
    Attack("Sidestep Slash", 24.1f),
  }, SkillType::Skill); //* basic attacks count as skills for Skill Boost

  //* Evade | Adventure: React
  inline const Skill EVADE("Evade", {
    // Sliding Slash
    Attack("Sliding Slash", 26.4f),
    // Standing Spin Slash
    Attack("Side Slash", 69.0f),
    Attack("Peerless Slash", 136.8f, Gauge::Up),
  });

  //* Skill 1 | Adventure: Attack
  inline const Skill SPIRIT_SLASH("Spirit Slash", {
    // Spirit Slash
    Attack("Spirit Slash I", 40.3f),
    Attack("Spirit Slash II", 44.8f),
    Attack("Spirit Slash III", 131.1f, Gauge::Up),
    // Spirit Step Slash
    Attack("Spirit Step Slash", 44.8f),
    // Charged Spirit Blade
    Attack("Charged Spirit Blade", 58.6f, Gauge::Up),
  }, SkillType::Skill);

  //* Skill 2 | Adventure: Attack
  inline const Skill BLADE_OF_TRUTH("Blade of Truth", {
    Attack("Blade of Truth - First hit", 24.15f, Gauge::Up),
    Attack("Blade of Truth - Second hit", 24.15f),
    Attack("Blade of Truth - Rupture I", 101.2f),
    Attack("Blade of Truth - Rupture II", 63.2f),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  inline const Skill MOMENT_OF_INSIGHT("Moment of Insight", {
    // Moment of Insight I
    Attack("Mandatory Gauge Level Down!", 0.0f, Gauge::Down), //* The windup already spends a level: pick this first, unless you parry with Moment of Insight I (see midori.md)
    Attack("Moment of Insight I", 88.5f, Gauge::Down),
    // Moment of Insight II
    Attack("Moment of Insight II", 141.4f, Gauge::Down),
    Attack("Great Moment of Insight II", 177.1f, Gauge::Down),
    // Moment of Insight III
    Attack("Moment of Insight III", 282.9f, Gauge::Down),
    Attack("Great Moment of Insight III - I", 101.42f, Gauge::Down),
    Attack("Great Moment of Insight III - II", 252.78f),
  }, SkillType::Skill);

  //* Ultimate
  inline const Skill FINAL_CURTAIN("Final Curtain", {
    Attack("Final Curtain", 296.1f),
    Attack("Final Curtain - Rupture I", 207.0f),
    Attack("Final Curtain - Rupture II", 46.0f),
  }, SkillType::Ultimate);

  //* Ultimate Info
  constexpr int ULT_MAX_ENERGY = 110;
  constexpr int ULT_INITIAL_ENERGY = 30;
  constexpr int ULT_COOLDOWN_S = 33*0.9; // Proof of mastery: Seasonal Master I reduce el cd en 10%

  //* All skills, to iterate over them
  inline const std::vector<Skill> ALL = {
    CHAIN_SLASH, EVADE, SPIRIT_SLASH, BLADE_OF_TRUTH, MOMENT_OF_INSIGHT, FINAL_CURTAIN,
  };
}

#endif
