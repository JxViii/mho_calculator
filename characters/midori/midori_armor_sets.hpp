#ifndef MIDORI_ARMOR_SETS_HPP
#define MIDORI_ARMOR_SETS_HPP

#include "../../armorSkills/armor_set.hpp"

#include <vector>

//! Armor sets Midori can load. Only these show up in her armor skills menu
//* Order: ArmorSet("name", {{"skill name", level}, ...}, "comment")
//* Skill names must match armor_skills::ALL exactly (armorSkills/armor_skill_list.hpp)
namespace midori
{
  //TODO: example sets, adjust the levels to the ones you actually use
  inline const std::vector<ArmorSet> ARMOR_SETS = {
    ArmorSet("Radiant Black Diablos", {{"Desperation", 1}, {"Radiant Power Surge", 1}}),
    ArmorSet("Radiant Pink Rathian", {{"Unshaken Resolve", 3}, {"Radiant Frenzy", 1}}),
  };
}

#endif
