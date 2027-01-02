#ifndef MC_HBG_VISAGES_HPP
#define MC_HBG_VISAGES_HPP

#include "visages/visage.hpp"

#include <vector>

//* Order: Visage(name, {buffs}, "comment")
namespace mc_hbg
{
  //TODO: Add visages for MC HBG. For now, no visages (the menu only shows "No visage")
  inline const std::vector<Visage> VISAGES = {
    Visage("Rad Azure Rathalos + 4 thunder",
          {
            Buff(6.5, External),
            Buff(6.5, External),
            Buff(5, Elemental, DmgType::Default, BuffApp::Next)
          }
    ),
  };
}

#endif // MC_HBG_VISAGES_HPP
