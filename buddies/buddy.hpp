#ifndef BUDDY_HPP
#define BUDDY_HPP

#include <array>
#include <string>

//* The buffs a buddy gives at one tier
class BuddyTier
{
  private:
    float _dmg_buff;
    float _aff_buff;
    float _elem_dmg_buff;
    float _elem_crit_buff;
    float _core_passive;

  public:
    // Constructors (every buff is optional, default 0)
    BuddyTier(float dmg_buff = 0.0f, float aff_buff = 0.0f, float elem_dmg_buff = 0.0f,
              float elem_crit_buff = 0.0f, float core_passive = 0.0f);

    // Getters
    float getDmgBuff() const;
    float getAffBuff() const;
    float getElemDmgBuff() const;
    float getElemCritBuff() const;
    float getCorePassive() const;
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
