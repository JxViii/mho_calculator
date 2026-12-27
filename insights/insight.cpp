#include "insight.hpp"

void Insight::modifier() const
{
  //* Does nothing, which makes sense
}

//* Adds a copy of each buff, with its current stacks. BuffSet then decides which ones boost each hit
void Insight::addBuffs(std::vector<Buff> &buffs) const
{
  for (const Buff &b : _buffs)
    buffs.push_back(b);
}

//* After a hit: Triggered / Next buffs gain a stack if the hit matches (the others ignore it)
void Insight::nextHit(const Attack &a, const Skill &s)
{
  for (Buff &b : _buffs)
    b.nextHit(a, s);
}

//* Start of a combo: every stack back to 0
void Insight::reset()
{
  for (Buff &b : _buffs)
    b.reset();
}

//* "Name - cost (number of stacks applied / total of stacks)"
std::string Insight::status() const
{
  std::string s = _name + " - " + std::to_string(_cost);
  for (const Buff &b : _buffs)
    if (b.getMaxStacks() > 1)
      s += " (" + std::to_string(b.getStacks()) + "/" + std::to_string(b.getMaxStacks()) + " stacks)";
  return s;
}
