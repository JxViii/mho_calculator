#ifndef MIDORI_VISAGES_HPP
#define MIDORI_VISAGES_HPP

#include "visages/visage.hpp"

#include <vector>

//! Visages Midori can use. Only these show up in her menu and visage comparison
//* Order: Visage(name, {buffs}, "comment")

namespace midori
{
  std::string ruger_aff_str = "This only adds the +24% fire when you hit, also this setup doesnt account for the 5% aff you will gain";
  std::string kush_no_conds_str = "This only adds the +24% fire when you hit";
  std::string kush_all_conds_str = "kushala with every multiplier";

  /*
  * Disclaimer
  * El core de elemental fijo (Ruger por ejemplo) ya da el % de elemental en el preview del adventurer
  * El bufo de 2 elementales (+5% de lo que sea) ya se aplica al adventurer
  * Debido a esto lo skipeo y dejo los aumentos situacionales
  * Ej. +24% fire element when... , Kushala conditions
  */

  inline const std::vector<Visage> VISAGES = {
    Visage("Radiant Rathian + 4 Fire", {
      Buff(10, Elemental, DmgType::Rupture, BuffApp::Triggered),
      Buff(24, Elemental, DmgType::Default, BuffApp::Next)
    })
  };
}

#endif