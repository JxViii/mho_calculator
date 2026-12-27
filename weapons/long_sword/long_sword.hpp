#ifndef LONG_SWORD_HPP
#define LONG_SWORD_HPP

#include <algorithm>
#include "helpers/buff.hpp"
#include "characters/character.hpp"

namespace ls
{
  constexpr int SPIRIT_GAUGE_MAX = 3;
  //* Global dmg bonus of each level, as a percentage: none, white +5% (x1.05), yellow +10%, red +20%
  const std::vector<float> SPIRIT_GAUGE_BONUS{0, 5, 10, 20};

  //* The most generic class I could do xd
  class SpiritGauge
  {
  private:
    int _level = 0;
    bool _dropped = false; //* did the last hit lower it
    std::vector<float> _bonus = SPIRIT_GAUGE_BONUS; //* the ones in use (an insight can change them)

  public:
    int getLevel() const { return _level; }
    std::string getColor() const;
    double bonus() const { return _bonus[_level]; } //* percentage: 20 at red = x1.20
    bool dropped() const { return _dropped; }

    void setSpiritGaugeBonus(std::vector<float> bonus) { _bonus = bonus; }

    /*
     * Logic behind hits that increase or decrease gauge
     */
    void afterHit(const Attack &attack)
    {
      _dropped = false;
      if (attack.getGauge() == Gauge::Up && _level < SPIRIT_GAUGE_MAX)
        _level++;
      else if (attack.getGauge() == Gauge::Down && _level > 0)
      {
        _level--;
        _dropped = true;
      }
    }

    void reset()
    {
      _level = 0;
      _dropped = false;
      _bonus = SPIRIT_GAUGE_BONUS;
    }
  };
};

class LongSwordCharacter : public Character
{
public:
  using Character::Character; //* same constructor as Character
protected:
  ls::SpiritGauge gauge;

  void weaponBuffs(std::vector<Buff> &b) const override;
  void weaponNextHit(const Attack &a) override;
  void weaponReset() override;
  std::string weaponStatus() const override;
};

#endif