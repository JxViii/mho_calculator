#include "buddy.hpp"

#include <stdexcept>

// ---------- BuddyTier ----------

// Constructors
BuddyTier::BuddyTier(float dmg_buff, float aff_buff, float elem_dmg_buff, float elem_crit_buff, float core_passive)
    : _dmg_buff(dmg_buff), _aff_buff(aff_buff), _elem_dmg_buff(elem_dmg_buff),
      _elem_crit_buff(elem_crit_buff), _core_passive(core_passive)
{
}

// Getters
float BuddyTier::getDmgBuff() const { return _dmg_buff; }
float BuddyTier::getAffBuff() const { return _aff_buff; }
float BuddyTier::getElemDmgBuff() const { return _elem_dmg_buff; }
float BuddyTier::getElemCritBuff() const { return _elem_crit_buff; }
float BuddyTier::getCorePassive() const { return _core_passive; }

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
