#ifndef MIDORI_VISAGES_HPP
#define MIDORI_VISAGES_HPP

#include "visages/visage.hpp"

#include <vector>

//* Order: Visage(name, {buffs}, "comment")
namespace mc_bow
{
  std::string ruger_aff_str = "This only adds the +24% fire when you hit, also this setup doesnt account for the 5% aff you will gain";
  std::string kush_no_conds_str = "This only adds the +24% fire when you hit";
  std::string kush_all_conds_str = "kushala with every multiplier";
  
//TODO: Add visages for Mc_bow. For now, just return an empty vector in mc_bow::visages().
  inline const std::vector<Visage> VISAGES ={
    Visage("Kushala + Dragon 4 + Sketches", {
      Buff(8, Elemental),     //* Kushala core
      Buff(31, Elemental),    //* elem dmg
      Buff(6.08f, Physical),  //* phys dmg (sketches)
    }, "Current test setup"),
    Visage("Kush Base", {Buff(24, Elemental)}, kush_no_conds_str),
    Visage("Kush Conditions", {
      Buff(8, Elemental),     //* Kushala core
      Buff(31, Elemental),    //* elem dmg
    }, kush_all_conds_str),
  };
}

#endif