#include "armor_skill.hpp"

#include <algorithm>

ArmorSkill::ArmorSkill(const std::string &name, const std::vector<std::vector<Buff>> &levels, const std::string &comment)
    : _name(name), _levels(levels), _comment(comment) {}

// Getters
const std::string &ArmorSkill::getName() const { return _name; }
const std::string &ArmorSkill::getComment() const { return _comment; }
int ArmorSkill::maxLevel() const { return static_cast<int>(_levels.size()); }

std::vector<Buff> ArmorSkill::at(int level) const
{
  if (level <= 0 || _levels.empty())
    return {}; //* not active: no buffs

  const int idx = std::clamp(level, 1, maxLevel()) - 1;
  return _levels[idx];
}
