#ifndef ARMOR_HPP
#define ARMOR_HPP

#include <string>
#include <vector>

#include "helpers/buff.hpp"

/*
 * An armor skill: one Buff per level (levels[0] = level 1)
 *   ArmorSkill("Name", {buff at Lv1, buff at Lv2, ...}, "comment")
 *   ArmorSkill("Flawless", {Buff(3, External), Buff(6, External), Buff(9, External)})
 * The buff says where it goes: External (dmg%, both parts), Physical or Elemental,
 * and it can have a condition like any other Buff (OnHit, Triggered, Next)
 */
class ArmorSkill
{
private:
  std::string _name;
  std::vector<Buff> _levels; //* _levels[0] = level 1
  std::string _comment;

public:
  ArmorSkill(const std::string &name, const std::vector<Buff> &levels, const std::string &comment = "");

  // Getters
  const std::string &getName() const;
  const std::string &getComment() const;
  int maxLevel() const; //* _levels.size()

  //* The buff at this level. Level 0 (not active) -> a buff that adds nothing, above maxLevel() -> the last level
  Buff at(int level) const;
};

#endif // ARMOR_HPP
