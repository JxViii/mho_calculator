#ifndef MIDORI_VISAGES_HPP
#define MIDORI_VISAGES_HPP

#include "../../visages/visage.hpp"

#include <vector>

//* Order: Visage(name, cost, core_elem_buff, core_phy_buff, elem_pct_buff, phy_pct_buff, aff_buff, "comment")
namespace mc_bow
{
  std::string ruger_aff_str = "This only adds the +24% fire when you hit, also this setup doesnt account for the 5% aff you will gain";
  std::string kush_no_conds_str = "This only adds the +24% fire when you hit";
  std::string kush_all_conds_str = "kushala with every multiplier";
  
//TODO: Add visages for Mc_bow. For now, just return an empty vector in mc_bow::visages().
  inline const std::vector<Visage> VISAGES ={
    Visage("Kushala + Dragon 4 + Sketches", 3, 8.0f, 0, 31.0f, 6.08f, 0.0f, "Current test setup"),
    Visage("Kush Base", 3, 0.0f, 0, 24.0f, 0, 0.0f, kush_no_conds_str),
    Visage("Kush Conditions", 3, 8.0f, 0, 31.0f, 0, 0.0f, kush_all_conds_str),
  };
}

#endif