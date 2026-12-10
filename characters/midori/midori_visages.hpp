#ifndef MIDORI_VISAGES_HPP
#define MIDORI_VISAGES_HPP

#include "../../visages/visage.hpp"

#include <vector>

//! Visages Midori can use. Only these show up in her menu and visage comparison
//* Order: Visage(name, cost, core_elem_buff, core_phy_buff, elem_pct_buff, phy_pct_buff, aff_buff, "comment")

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
    Visage("Ruger Aidal", 3, 0.0f, 0, 24.0f, 0, 0.0f, ruger_aff_str),
    Visage("Kush Base", 3, 0.0f, 0, 24.0f, 0, 0.0f, kush_no_conds_str),
    Visage("Kush Conditions", 3, 8.0f, 0, 31.0f, 0, 0.0f, kush_all_conds_str)
  };
}

#endif