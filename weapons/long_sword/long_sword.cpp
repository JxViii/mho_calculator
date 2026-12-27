#include "long_sword.hpp"

#include <sstream>

std::string ls::SpiritGauge::getColor() const
{
  switch (getLevel())
  {
    case 0:
      return "none";
    case 1:
      return "white";
    case 2:
      return "yellow";
    default:
      return "red";
  }
}

void LongSwordCharacter::weaponBuffs(std::vector<Buff> &b) const
{
  Buff gaugeBuff(gauge.bonus(), BuffType::Global_Bucket);
  b.push_back(gaugeBuff);
}
void LongSwordCharacter::weaponNextHit(const Attack &a)
{
  gauge.afterHit(a);
}
void LongSwordCharacter::weaponReset()
{
  gauge.reset();
}
std::string LongSwordCharacter::weaponStatus() const
{
  std::ostringstream s;
  s << "Spirit Gauge: " << gauge.getColor() << " (x" << 1 + gauge.bonus() / 100 << ")"; //* "Spirit Gauge: red (x1.2)"
  return s.str();
}