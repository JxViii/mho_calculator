#ifndef MC_LS_VISAGES_HPP
#define MC_LS_VISAGES_HPP

#include "../../visages/visage.hpp"

#include <vector>

//! Visages MC LS can use. Only these show up in his menu and visage comparison
//* Order: Visage(name, cost, core_elem_buff, core_phy_buff, elem_pct_buff, phy_pct_buff, aff_buff, "comment")
namespace mc_ls
{ 
//TODO: Add visages for Mc_bow. For now, just return an empty vector in mc_bow::visages().
  inline const std::vector<Visage> VISAGES ={
    Visage("Kushala + Dragon 4 + Sketches", 3, 8.0f, 0, 31.0f, 6.08f, 0.0f, "Current test setup"),
    Visage("Dragon +4", 3, 0.0f, 0, 24.0f, 0, 0.0f, "Plain lvl 1 dragon"),
    Visage("Kush Conditions", 3, 8.0f, 0, 7.0f, 0, 0.0f,"kushala conditions"),
    Visage("Kush Stun", 3, 0, 0, 7.0f, 0, 0.0f,"kushala stun"),
    Visage("Kush Broken", 3, 8.0f, 0, 0, 0, 0.0f,"kushala broken part"),
  };
}

#endif // MC_LS_VISAGES_HPP
