#include "armor_skill.hpp"
#include <algorithm>

ArmorLevel::ArmorLevel(int dmg_pct, int elem_dmg_pct)
    : _dmg_pct(dmg_pct), _elem_dmg_pct(elem_dmg_pct) {}

int ArmorLevel::getDmgPct() const { return _dmg_pct; }
int ArmorLevel::getElemDmgPct() const { return _elem_dmg_pct; }


ArmorSkill::ArmorSkill(const std::string &name, const std::vector<ArmorLevel> &levels,
                       const std::string &comment)
    : _name(name), _levels(levels), _comment(comment) {}

// Getters
const std::string &ArmorSkill::getName() const { return _name; }
const std::string &ArmorSkill::getComment() const { return _comment; }
int ArmorSkill::maxLevel() const { return static_cast<int>(_levels.size()); }

//* level 0 (o negativo) -> inactiva, {0, 0}
//* level > maxLevel() -> se recorta al último nivel
ArmorLevel ArmorSkill::at(int level) const {
  if (level <= 0 || _levels.empty())
    return ArmorLevel();

  const int idx = std::clamp(level, 1, maxLevel()) - 1;
  return _levels[idx];
}

int ArmorSkill::getDmgPct(int level) const { return at(level).getDmgPct(); }
int ArmorSkill::getElemDmgPct(int level) const { return at(level).getElemDmgPct(); }