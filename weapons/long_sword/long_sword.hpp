#ifndef LONG_SWORD_HPP
#define LONG_SWORD_HPP

#include <algorithm>
#include "helpers/buff.hpp"
#include "characters/character.hpp"

namespace ls
{
  constexpr int SPIRIT_GAUGE_MAX = 3;
  const std::vector<float> SPIRIT_GAUGE_MULT{1.0, 1.05, 1.10, 1.20};

  //* The most generic class I could do xd
  class SpiritGauge
  {
  private:
    int _level = 0;
    bool _dropped = false; //* did the last hit lower it
    std::vector<float> _mult = SPIRIT_GAUGE_MULT;

  public:
    int getLevel() const { return _level; }
    std::string getColor() const;
    double mult() const { return _mult[_level]; }
    bool dropped() const { return _dropped; }

    void setSpiritGaugeMult(std::vector<float> mult) { _mult = mult; }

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
      _mult = SPIRIT_GAUGE_MULT;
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