#ifndef MC_BOW_ARMOR_SETS_HPP
#define MC_BOW_ARMOR_SETS_HPP

#include "../../armorSkills/armor_set.hpp"

#include <vector>

//! Armor sets Mc_bow can load. Only these show up in the armor skills menu
//* Order: ArmorSet("name", {{"skill name", level}, ...}, "comment")
//* Skill names must match armor_skills::ALL exactly (armorSkills/armor_skill_list.hpp)
namespace mc_bow
{
//TODO: Add armor sets for Mc_bow. For now, no presets.
  inline const std::vector<ArmorSet> ARMOR_SETS = {
    ArmorSet("RBD 7Charge", {{"Desperation", 1}, {"Radiant Power Surge", 1}, {"Charge Power Shot", 7}, {"Flawlesss",1}}),
    ArmorSet("RPR 7Charge", {{"Unshaken Resolve", 3}, {"Radiant Frenzy", 1}, {"Charge Power Shot", 7}}),
    ArmorSet("RBD 7Elem", {{"Desperation", 1}, {"Radiant Power Surge", 1}, {"Elemental Dmg Up", 7}}),
    ArmorSet("RBD 7Elem (vs nonrad)",{{"Desperation", 1}, {"Radiant Power Surge", 1}}),
  };
}
#endif
