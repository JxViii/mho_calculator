#include "buddy.hpp"

#include <stdexcept>

// ---------- Buddy ----------

// Constructors
Buddy::Buddy(const std::string &name, const BuddyTier &tier1, const BuddyTier &tier2, const BuddyTier &tier3)
    : _name(name), _tiers{tier1, tier2, tier3}
{
}

// Getters
const std::string &Buddy::getName() const { return _name; }

const BuddyTier &Buddy::tier(int tier) const
{
  if (tier < 1 || tier > TIERS)
    throw std::out_of_range("Buddy \"" + _name + "\" has no tier " + std::to_string(tier) + " (only 1 to 3)");
  return _tiers[tier - 1];
}
