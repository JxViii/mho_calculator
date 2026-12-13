#ifndef MIDORI_SKILLS_HPP
#define MIDORI_SKILLS_HPP

#include "../../helpers/skill.hpp"

#include <vector>

//! Midori moveset (Classic). Every mv is the Motion Value in % (26.4% -> 26.4f)
//* Spirit Gauge: add Gauge::Up or Gauge::Down after the mv for attacks that raise or lower it
//*   Attack("Spirit Slash III", 114 * MV_SCALE, Gauge::Up),
//* Leave it out (= Gauge::None) for attacks that don't change it
//* Usage: midori::CHAIN_SLASH.attack("Chain Slash III").getMv()
namespace midori
{
  //* Midori's real motion values are whole numbers x 1.15. The game shows them rounded to 1 decimal
  //* (Chain Slash I shows 26.4% but is 23 x 1.15 = 26.45%), so they're written as base * MV_SCALE
  //* Confirmed with 14 in-game hits (see midori.md): only the exact values fit all of them
  constexpr float MV_SCALE = 1.15f;

  //* Basic Attack | Adventure: Attack
  inline const Skill CHAIN_SLASH("Chain Slash", {
    // Chain Slash
    Attack("Chain Slash I", 23 * MV_SCALE),
    Attack("Chain Slash II", 13 * MV_SCALE),
    Attack("Chain Slash III", 21 * MV_SCALE),
    Attack("Chain Slash IV", 30 * MV_SCALE),
    Attack("Chain Slash V", 45 * MV_SCALE),
    // Sidestep Slash
    Attack("Sidestep Slash", 21 * MV_SCALE),
  }, SkillType::Skill); //* basic attacks count as skills for Skill Boost

  //* Evade | Adventure: React
  inline const Skill EVADE("Evade", {
    // Sliding Slash
    Attack("Sliding Slash", 23 * MV_SCALE),
    // Standing Spin Slash
    Attack("Side Slash", 60 * MV_SCALE),
    Attack("Peerless Slash", 119 * MV_SCALE, Gauge::Up),
  });

  //* Skill 1 | Adventure: Attack
  inline const Skill SPIRIT_SLASH("Spirit Slash", {
    // Spirit Slash
    Attack("Spirit Slash I", 35 * MV_SCALE),
    Attack("Spirit Slash II", 39 * MV_SCALE),
    Attack("Spirit Slash III", 114 * MV_SCALE, Gauge::Up),
    // Spirit Step Slash
    Attack("Spirit Step Slash", 39 * MV_SCALE),
    // Charged Spirit Blade
    Attack("Charged Spirit Blade", 51 * MV_SCALE, Gauge::Up),
  }, SkillType::Skill);

  //* Skill 2 | Adventure: Attack
  inline const Skill BLADE_OF_TRUTH("Blade of Truth", {
    Attack("Blade of Truth - First hit", 21 * MV_SCALE, Gauge::Up),
    Attack("Blade of Truth - Second hit", 21 * MV_SCALE),
    Attack("Blade of Truth - Rupture I", 88 * MV_SCALE),
    Attack("Blade of Truth - Rupture II", 55 * MV_SCALE),
  }, SkillType::Skill);

  //* Skill 3 | Adventure: Burst
  inline const Skill MOMENT_OF_INSIGHT("Moment of Insight", {
    // Moment of Insight I
    Attack("Mandatory Gauge Level Down!", 0.0f, Gauge::Down), //* The windup already spends a level: pick this first, unless you parry with Moment of Insight I (see midori.md)
    Attack("Moment of Insight I", 77 * MV_SCALE, Gauge::Down),
    // Moment of Insight II
    Attack("Moment of Insight II", 123 * MV_SCALE, Gauge::Down),
    Attack("Great Moment of Insight II", 154 * MV_SCALE, Gauge::Down),
    // Moment of Insight III
    Attack("Moment of Insight III", 246 * MV_SCALE, Gauge::Down),
    //* Great Moment of Insight III: one attack in game (354.2% = 308 x 1.15) that lands as two hits.
    //* The hits get different drop stacks (the 2nd one already has the stack the 1st one activated),
    //* so the split comes from in-game damage with that in mind: 91 + 217 = 308
    Attack("Great Moment of Insight III - I", 91 * MV_SCALE, Gauge::Down),
    Attack("Great Moment of Insight III - II", 217 * MV_SCALE),
  }, SkillType::Skill);

  //* Ultimate
  inline const Skill FINAL_CURTAIN("Final Curtain", {
    Attack("Final Curtain", 296.1f),
    Attack("Final Curtain - Rupture I", 180 * MV_SCALE),
    Attack("Final Curtain - Rupture II", 40 * MV_SCALE),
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
