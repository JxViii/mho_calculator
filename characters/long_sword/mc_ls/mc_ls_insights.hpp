#ifndef MC_LS_INSIGHTS
#define MC_LS_INSIGHTS

#include "insights/insight.hpp"
#include "weapons/long_sword/long_sword.hpp"

class LingeringSpirit : public Insight
{
  ls::SpiritGauge &_gauge;
  std::vector<float> _mult = {1.0, 1.1, 1.2, 1.4};

public:
  LingeringSpirit(const std::string &name, int cost, std::string comment, ls::SpiritGauge &gauge)
      : Insight(name, cost, {}, comment),
        _gauge(gauge) {}

  void modifier() const override
  {
    _gauge.setSpiritGaugeMult(_mult);
  }

};

#endif
