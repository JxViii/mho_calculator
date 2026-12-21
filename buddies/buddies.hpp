#ifndef BUDDIES_HPP
#define BUDDIES_HPP

#include "buddy.hpp"

#include <string>
#include <vector>

//! Preloaded buddies. Every buff is a percentage (10% -> 10.0f), and any you leave out is 0
//* Order: Buddy(name, {tier 1}, {tier 2}, {tier 3})
//*  each tier: {dmg_buff, aff_buff, elem_dmg_buff, elem_crit_buff, core_passive}
//? Usage: buddies::find("Name")->tier(3).getDmgBuff()
namespace buddies
{
  //* All buddies, to iterate over them (add each new buddy here)
  inline const std::vector<Buddy> ALL = {
    Buddy("Kojiro",
          {2.0f, 0, 0, 0, 30.0f},  // Tier 1
          {3.5f, 0, 0, 0, 40.0f},  // Tier 2
          {5.0f, 0, 0, 0, 50.0f}), // Tier 3
    Buddy("R Palico",
          {0.6f, 0, 0, 0, 0.0f},  // Tier 1
          {0.8f, 0, 0, 0, 0.0f},  // Tier 2
          {1.0f, 0, 0, 0, 0.0f}), // Tier 3    
  };

  //* Looks up a buddy by name. Returns nullptr if there isn't one
  inline const Buddy *find(const std::string &name)
  {
    for (const Buddy &b : ALL)
      if (b.getName() == name)
        return &b;
    return nullptr;
  }
}

#endif
