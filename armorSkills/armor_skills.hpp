#ifndef ARMOR_SKILLS_LIST_HPP
#define ARMOR_SKILLS_LIST_HPP

#include "armor_skill.hpp"
#include <string>
#include <vector>

//! TODO: Implement to menu: Armor skills are not implemented in the menu yet, so they are not used in the calculations yet

//* Order: ArmorSkill(name, {{dmg_pct_lvl1, elem_dmg_pct_lvl1}, {dmg_pct_lvl2, elem_dmg_pct_lvl2}, ...}, "comment")
namespace armor_skills
{
  inline const std::vector<ArmorSkill> ALL = {
    ArmorSkill("Elemental Dmg Up (vs Radiants)", {{0,8},{0,15},{0,23},{0,30},{0,40},{0,50},{0, 70}},
                "Increases elemental damage by against Radiants"),
    ArmorSkill("Desperation", {{23,0}}, "Radiant Black Diablos Set"),
    ArmorSkill("Radiant Power Surge", {{9,0}}, "Radiant Black Diablos Set"),
    ArmorSkill("Unshaken Resolve", {{0,0}}, "Radiant Pink Rathian Set"),
    //TODO: Add more armor skills here as needed
  };

  inline const ArmorSkill *find(const std::string &name)
  {
    for (const ArmorSkill &s : ALL)
      if (s.getName() == name)
        return &s;
    return nullptr;
  }
}
#endif