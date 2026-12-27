#ifndef BUDDY_HPP
#define BUDDY_HPP

#include <array>
#include <string>
#include <vector>

#include "helpers/buff.hpp"

/*
 * The buffs a buddy gives at one tier
 *   BuddyTier({buffs})
 *   BuddyTier({
 *       Buff(3.5, Global),     // dmg buff, x1.035 on the whole hit (every Buff is a percentage, Global too)
 *       Buff(40, Elemental),   // core passive
 *   })
 * Elem dmg % is Buff(x, Elemental), elem crit dmg is Buff(x, Elemental_Crit)
 * No affinity here: a buddy's affinity already shows in the character's stats tab in game
 */
class BuddyTier
{
private:
  std::vector<Buff> _buffs; //* everything that boosts the damage (Static, OnHit or Triggered)

public:
  // Constructor: no buffs by default (= no buddy)
  BuddyTier(const std::vector<Buff> &buffs = {}) : _buffs(buffs) {}

  // Getters
  const std::vector<Buff> &getBuffs() const { return _buffs; }
};

class Buddy
{
public:
  static constexpr int TIERS = 3; //* Every buddy has tiers 1, 2 and 3

private:
  std::string _name;
  std::array<BuddyTier, TIERS> _tiers;

public:
  // Constructors
  Buddy(const std::string &name, const BuddyTier &tier1, const BuddyTier &tier2, const BuddyTier &tier3);

  // Getters
  const std::string &getName() const;

  // Buffs at the given tier (1 to 3). Throws std::out_of_range otherwise
  const BuddyTier &tier(int tier) const;
};

#endif
