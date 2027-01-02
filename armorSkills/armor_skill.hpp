#ifndef ARMOR_HPP
#define ARMOR_HPP

#include <string>
#include <vector>

#include "helpers/buff.hpp"

/*
 * An armor skill: a list of Buffs per level (levels[0] = level 1)
 *   ArmorSkill("Name", {{buffs at Lv1}, {buffs at Lv2}, ...}, "comment")
 *   ArmorSkill("Flawless", {{Buff(3, External)}, {Buff(6, External)}, {Buff(9, External)}})
 *   A level with two buffs: {Buff(10, External), Buff(5, Elemental)}
 * Each buff says where it goes: External (dmg%, both parts), Physical or Elemental,
 * and it can have a condition like any other Buff (OnHit, Triggered, Next)
 */
class ArmorSkill
{
private:
  std::string _name;
  std::vector<std::vector<Buff>> _levels; //* _levels[0] = every buff at level 1
  std::string _comment;

public:
  ArmorSkill(const std::string &name, const std::vector<std::vector<Buff>> &levels, const std::string &comment = "");

  // Getters
  const std::string &getName() const;
  const std::string &getComment() const;
  int maxLevel() const; //* _levels.size()

  //* Every buff at this level. Level 0 (not active) -> no buffs, above maxLevel() -> the last level
  std::vector<Buff> at(int level) const;
};

#endif // ARMOR_HPP
