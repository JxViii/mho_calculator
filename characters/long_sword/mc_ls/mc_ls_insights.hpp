#ifndef MC_LS_INSIGHTS
#define MC_LS_INSIGHTS

#include "insights/insight.hpp"
#include "weapons/long_sword/long_sword.hpp"

class LingeringSpirit : public Insight
{
  ls::SpiritGauge &_gauge;
  std::vector<float> _bonus = {0, 10, 20, 40}; //* the gauge's bonus doubles: white +10%, yellow +20%, red +40% (x1.40)

public:
  LingeringSpirit(const std::string &name, int cost, std::string comment, ls::SpiritGauge &gauge)
      : Insight(name, cost, {}, comment),
        _gauge(gauge) {}

  void modifier() const override
  {
    _gauge.setSpiritGaugeBonus(_bonus);
  }

};

#endif
