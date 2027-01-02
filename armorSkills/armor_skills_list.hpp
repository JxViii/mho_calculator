#ifndef ARMOR_SKILLS_LIST_HPP
#define ARMOR_SKILLS_LIST_HPP

#include "armor_skill.hpp"
#include <string>
#include <vector>

//* Order: ArmorSkill(name, {{buffs at Lv1}, {buffs at Lv2}, ...}, "comment")
//*   Each level is a list, so a level can have more than one buff: {Buff(10, External), Buff(5, Elemental)}
//*   dmg% (both parts) -> Buff(x, External), physical only -> Buff(x, Physical), elemental only -> Buff(x, Elemental)
namespace armor_skills
{
  inline const std::vector<ArmorSkill> ALL = {
    ArmorSkill("Elemental Dmg Up", {
        {Buff(8, Elemental)},
        {Buff(15, Elemental)},
        {Buff(23, Elemental)},
        {Buff(30, Elemental)},
        {Buff(40, Elemental)},
        {Buff(50, Elemental)},
        {Buff(70, Elemental)},
    }, "Increases elemental damage by against Radiants"),

    ArmorSkill("Flawless", {
        {Buff(3, External)},
        {Buff(6, External)},
        {Buff(9, External)},
    }),

    //* RBD
    ArmorSkill("Desperation", {
        {Buff(23, External)},
    }, "Radiant Black Diablos Set"),

    ArmorSkill("Radiant Power Surge", {
        {Buff(9, External)},
    }, "Radiant Black Diablos Set"),

    //* RPR
    ArmorSkill("Unshaken Resolve", {
        {Buff(3, External)},
        {Buff(6, External)},
        {Buff(12, External)},
    }, "Radiant Pink Rathian Set"),

    ArmorSkill("Radiant Frenzy", {
        {Buff(10, External)},
    }, "Radiant Pink Rathian Set"),

    //* Rangeds
    ArmorSkill("Charge Power Shot", {
        {Buff(5, External)},
        {Buff(9, External)},
        {Buff(14, External)},
        {Buff(19, External)},
        {Buff(24, External)},
        {Buff(29, External)},
        {Buff(37, External)},
    }, "Bow only"),

    ArmorSkill("Capacity Boost", {
        {Buff(4, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(8, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(12, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(16, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(20, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(24, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(31, External, DmgType::Reload, BuffApp::Triggered)},
    }),

    //* Swords
    ArmorSkill("Flash Draw", {
        {Buff(4, External, DmgType::Seathe, BuffApp::Triggered)},
        {Buff(8, External, DmgType::Seathe, BuffApp::Triggered)},
        {Buff(12, External, DmgType::Seathe, BuffApp::Triggered)},
        {Buff(16, External, DmgType::Seathe, BuffApp::Triggered)},
        {Buff(20, External, DmgType::Seathe, BuffApp::Triggered)},
        {Buff(24, External, DmgType::Seathe, BuffApp::Triggered)},
        {Buff(31, External, DmgType::Seathe, BuffApp::Triggered)},
    }),

    ArmorSkill("Charge Up", {
        {Buff(4, External)},
        {Buff(8, External)},
        {Buff(12, External)},
        {Buff(16, External)},
        {Buff(20, External)},
        {Buff(24, External)},
        {Buff(31, External)},
    }),

    //* S1 - Season 1
    
    ArmorSkill("Synergic Charge", {
        {Buff(12, External)},
        {Buff(19, External)},
        {Buff(27, External)},
        {Buff(35, External)},
        {Buff(45, External)}
      }, "Applies after full stamina for 10s"),

    ArmorSkill("Concentration: Reload", {
        {Buff(6, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(12, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(19, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(26, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(33, External, DmgType::Reload, BuffApp::Triggered)},
        {Buff(45, External, DmgType::Reload, BuffApp::Triggered)},
        }, "When hitting broken parts after reloading"
    ),

    ArmorSkill("Extinction Surge", {
        {Buff(4, Elemental)},
        {Buff(8, Elemental)},
        {Buff(12, Elemental)},
        {Buff(16, Elemental)},
        {Buff(21, Elemental)},
        {Buff(30, Elemental)},
        },"After roar/enrage, etc so always active"
    ),

    ArmorSkill("Thunder Surge", {
        {Buff(6, Elemental)},
        {Buff(9, Elemental)},
        {Buff(12, Elemental)},
        {Buff(18, Elemental)},
        {Buff(24, Elemental)},
        {Buff(33, Elemental)},
        }, "After hitting weak part or crystal (3 stacks)"
    ),

    ArmorSkill("Flame Surge", {
        {Buff(4, Elemental)},
        {Buff(8, Elemental)},
        {Buff(12, Elemental)},
        {Buff(16, Elemental)},
        {Buff(20, Elemental)},
        {Buff(27, Elemental)},
        }, "After hitting weak part or crystal, 10s"
    ),

    ArmorSkill("Tidal Surge", {
        {Buff(4, Elemental)},
        {Buff(8, Elemental)},
        {Buff(12, Elemental)},
        {Buff(16, Elemental)},
        {Buff(20, Elemental)},
        {Buff(27, Elemental)},
        }, "After gaining or consuming Synergy, 10s uptime"
    ),

    ArmorSkill("Frost Surge", {
        {Buff(2, Elemental)},
        {Buff(3, Elemental)},
        {Buff(4, Elemental)},
        {Buff(6, Elemental)},
        {Buff(8, Elemental)},
        {Buff(10, Elemental)},
        }, "After squadmate or coop skill , 10s uptime"
    ),
    
    ArmorSkill("Disruptor Strike", {
        {Buff(3, External)},
        {Buff(7.5, External)},
        {Buff(12, External)},
        {Buff(15, External)},
    }, "When hitting a weak point (3 stacks)"
  ),

    ArmorSkill("Crystalshatter Pursuit", { 
        {Buff(6, External), Buff(2, Affinity)},
        {Buff(14, External), Buff(2, Affinity)},
        {Buff(22, External), Buff(4, Affinity)},
        {Buff(30, External), Buff(4, Affinity)},
        {Buff(36, External), Buff(4, Affinity)},
        {Buff(42, External), Buff(4, Affinity)},
    }, "When squadmates break monster parts or inflict Crystal Suppression"
  ),

    ArmorSkill("Skyglow Suppression", { 
      {Buff(6, External)},
    }, "When squadmate skill or coop, gain dmg stack (up to 3). Extra dmg vs radiants"
  ),

    ArmorSkill("Skyglow Suppression (vs radiant)", { 
      {Buff(12, External)},
    }, "When squadmate skill or coop, gain dmg stack (up to 3). Extra dmg vs radiants"
),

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
