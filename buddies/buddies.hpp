#ifndef BUDDIES_HPP
#define BUDDIES_HPP

#include "buddy.hpp"

#include <string>
#include <vector>

//! Preloaded buddies. Every buff is a percentage (10% -> 10.0f)
//* Order: Buddy(name, tier 1, tier 2, tier 3)
//*  each tier: BuddyTier({buffs})  (see buddy.hpp)
//? Usage: buddies::find("Name")->tier(3).getBuffs()
namespace buddies
{
  //* All buddies, to iterate over them (add each new buddy here)
  inline const std::vector<Buddy> ALL = {
    Buddy("Kojiro",
          BuddyTier({Buff(2, Global), Buff(30, Elemental, DmgType::Rupture, BuffApp::Triggered)}),  // Tier 1
          BuddyTier({Buff(3.5, Global), Buff(40, Elemental, DmgType::Rupture, BuffApp::Triggered)}),  // Tier 2
          BuddyTier({Buff(5, Global), Buff(50, Elemental, DmgType::Rupture, BuffApp::Triggered)})
    ),
    Buddy("SSR Buddy Off Element",
          BuddyTier({Buff(2, Global)}),  // Tier 1
          BuddyTier({Buff(3.5, Global)}),  // Tier 2
          BuddyTier({Buff(5, Global)})
    )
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
