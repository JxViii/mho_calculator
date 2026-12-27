#ifndef MC_LS_VISAGES_HPP
#define MC_LS_VISAGES_HPP

#include "visages/visage.hpp"

#include <vector>

//! Visages MC LS can use. Only these show up in his menu and visage comparison
//* Order: Visage(name, {buffs}, "comment")
namespace mc_ls
{
  inline const std::vector<Visage> VISAGES ={
    Visage("Rad Rathian + 4 fire",
          {Buff(10, Elemental, DmgType::Rupture, BuffApp::Triggered),
          (Buff(24, Elemental, DmgType::Default, BuffApp::Next))}),
    Visage("Legiana + 2 Combat",
          {(Buff(24, Elemental, DmgType::Default, BuffApp::Next))})
  };
}

#endif // MC_LS_VISAGES_HPP
