#include "midori.hpp"
#include "midori_skills.hpp"
#include "midori_visages.hpp"
#include "midori_armor_sets.hpp"

#include <algorithm>
#include <iomanip>  
#include <sstream>  

// ---------- Data ----------
const std::vector<Skill> &Midori::skills() const { return midori::ALL; }
const std::vector<Visage> &Midori::visages() const { return midori::VISAGES; }
const std::vector<ArmorSet> &Midori::armorSets() const { return midori::ARMOR_SETS; }

float Midori::corePassive(const Stats &s) const
{
  //! Every 1% affinity, dmg% += 0.25, cap = 22.5%
  //! Every 1 point of elem_ad exceeding 1000 -> dmg% += 0.025
  const double aff_bonus = std::clamp(s.getAff() * 0.25, 0.0, 22.5);
  const double elem_bonus = (s.getElemAd() > 1000) ? (s.getElemAd() - 1000) * 0.025 : 0.0;
  return static_cast<float>(aff_bonus + elem_bonus);
}

// ---------- Exclusive trait ----------

void Midori::traitBuffs(std::vector<Buff> &buffs) const
{
  if (_stacks > 0)
    buffs.push_back(Buff(DROP_BONUS * _stacks, BuffType::Global_Bucket)); //* 2 stacks -> +10% into the global bucket
}

//* Runs after the weapon's nextHit, so ls::SpiritGauge -> gauge.dropped() already tells if THIS hit lowered the gauge
void Midori::traitNextHit(const Attack &a)
{
  //* Case that this hit was the one that activated the drop stacks
  if (a.getMv() > 0)
  {
    _stacks = std::min(_stacks + _pending, MAX_STACKS);
    _pending = 0;
  }
  //* Case where this hit was the one that lowered the gauge
  if (gauge.dropped())
    _pending = std::min(_pending + 1, MAX_STACKS);
}

void Midori::traitReset()
{
  _stacks = 0;
  _pending = 0;
}

std::string Midori::traitStatus() const
{
  std::ostringstream s;
  s << "Drop stacks: " << _stacks << "/" << MAX_STACKS
    << " (x" << std::fixed << std::setprecision(2) << 1 + DROP_BONUS * _stacks / 100 << ")";
  if (_pending > 0)
    s << " +" << _pending << " pending";
  return s.str();
}