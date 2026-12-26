#ifndef ARMOR_SKILLS_LIST_HPP
#define ARMOR_SKILLS_LIST_HPP

#include "armor_skill.hpp"
#include <string>
#include <vector>

//* Order: ArmorSkill(name, {buff at Lv1, buff at Lv2, ...}, "comment")
//*   dmg% (both parts) -> Buff(x, External), physical only -> Buff(x, Physical), elemental only -> Buff(x, Elemental)
namespace armor_skills
{
  inline const std::vector<ArmorSkill> ALL = {
    ArmorSkill("Elemental Dmg Up", {Buff(8, Elemental), Buff(15, Elemental), Buff(23, Elemental), Buff(30, Elemental), Buff(40, Elemental), Buff(50, Elemental), Buff(70, Elemental)},
               "Increases elemental damage by against Radiants"),
    ArmorSkill("Flawless", {Buff(3, External), Buff(6, External), Buff(9, External)}),
    //* RBD
    ArmorSkill("Desperation", {Buff(23, External)}, "Radiant Black Diablos Set"),
    ArmorSkill("Radiant Power Surge", {Buff(9, External)}, "Radiant Black Diablos Set"),
    //* RPR
    ArmorSkill("Unshaken Resolve", {Buff(3, External), Buff(6, External), Buff(12, External)}, "Radiant Pink Rathian Set"),
    ArmorSkill("Radiant Frenzy", {Buff(10, External)}, "Radiant Pink Rathian Set"),

    //* Rangeds
    ArmorSkill("Charge Power Shot", {Buff(5, External), Buff(9, External), Buff(14, External), Buff(19, External), Buff(24, External), Buff(29, External), Buff(37, External)},
               "Bow only"),
    ArmorSkill("Capacity Boost", {Buff(4, External), Buff(8, External), Buff(12, External), Buff(16, External), Buff(20, External), Buff(24, External), Buff(31, External)}),

    //* Swords
    ArmorSkill("Flash Draw", {
        Buff(4, External, DmgType::Seathe, BuffApp::Triggered),   
        Buff(8, External, DmgType::Seathe, BuffApp::Triggered),  
        Buff(12, External, DmgType::Seathe, BuffApp::Triggered),  
        Buff(16, External, DmgType::Seathe, BuffApp::Triggered), 
        Buff(20, External, DmgType::Seathe, BuffApp::Triggered),  
        Buff(24, External, DmgType::Seathe, BuffApp::Triggered),  
        Buff(31, External, DmgType::Seathe, BuffApp::Triggered), 
    }), 
  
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