#ifndef MC_HBG_ARMOR_SETS_HPP
#define MC_HBG_ARMOR_SETS_HPP

#include "armorSkills/armor_set.hpp"

#include <vector>

//! Armor sets MC HBG can load. Only these show up in the armor skills menu
//* Order: ArmorSet("name", {{"skill name", level}, ...}, "comment")
//* Skill names must match armor_skills::ALL exactly (armorSkills/armor_skill_list.hpp)
namespace mc_hbg
{
  // TODO: Add armor sets for MC HBG. For now, no presets (armor skills can still be set one by one)
  inline const std::vector<ArmorSet> ARMOR_SETS = {
      ArmorSet("RBD 7Charge", {{"Desperation", 1}, {"Radiant Power Surge", 1}, {"Capacity Boost", 7}, {"Concentration: Reload", 3}}),
      ArmorSet("RPR 7Charge", {{"Unshaken Resolve", 3}, {"Radiant Frenzy", 1}, {"Capacity Boost", 7}, {"Concentration: Reload", 3}}),
      // ArmorSet("RBD 7Elem", {{"Desperation", 1}, {"Radiant Power Surge", 1}, {"Elemental Dmg Up", 7}}),
      // ArmorSet("RBD 7Elem (vs nonrad)", {{"Desperation", 1}, {"Radiant Power Surge", 1}}),

      // S1
      ArmorSet("Dfl + Charge Up", {{"Capacity Boost", 7}, {"Charge Up", 6}, {"Concentration: Reload", 3}, {"Synergic Charge", 2}}),
      ArmorSet("Dfl + Umbral Ruger", {{"Capacity Boost", 7}, {"Skyglow Suppression", 1}, {"Disruptor Strike", 3}, {"Concentration: Reload", 3}, {"Crystalshatter Pursuit", 2}}),

      //S1 - r17
      // ArmorSet("r17 - Dfl + Charge Up", {{"Capacity Boost", 7}, {"Charge Up", 6}, {"Concentration: Reload", 5}, {"Synergic Charge", 3}}),
      // ArmorSet("r17 -Dfl + Umbral Ruger", {{"Capacity Boost", 7}, {"Skyglow Suppression", 1}, {"Disruptor Strike", 3}, {"Concentration: Reload", 4}, {"Crystalshatter Pursuit", 4}}),

      // ArmorSet("Umbral, 7Dragon", {{"Elemental Dmg Up", 7}, {"Skyglow Suppression (vs radiant)", 1}, {"Disruptor Strike", 3}, {"Crystalshatter Pursuit", 2},{"Extinction Surge", 3}})};
}

#endif // MC_HBG_ARMOR_SETS_HPP
