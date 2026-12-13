#include "armor_skill.hpp"

ArmorSkill::ArmorSkill(const std::string &name, const std::vector<ArmorLevel> &levels, const std::string &comment)
    : _name(name), _levels(levels), _comment(comment) {}

// Getters
const std::string &ArmorSkill::getName() const { return _name; }
const std::string &ArmorSkill::getComment() const { return _comment; }
int ArmorSkill::maxLevel() const { return static_cast<int>(_levels.size()); }
ArmorLevel ArmorSkill::at(int level) const
{
    if (level <= 0)
        return ArmorLevel{0, 0}; // Level 0 is inactive
    if (level > maxLevel())
        level = maxLevel(); // Clamp to max level
    return _levels[level - 1]; // Levels are 1-indexed in the vector
}