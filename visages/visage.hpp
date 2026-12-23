#ifndef VISAGES_HPP
#define VISAGES_HPP

#include <string>
#include <vector>

#include "helpers/buff.hpp"

/*
 * A visage setup: the buffs it gives (core, set bonus, potentials...) and an optional note
 *   Visage("Name", {buffs}, "comment")
 * No affinity here: the visage's affinity already shows in the character's stats tab in game,
 * so it's already in the stats you enter
 */
class Visage
{
private:
  std::string _name;
  std::vector<Buff> _buffs;
  std::string _comment;

public:
  Visage(const std::string &name, const std::vector<Buff> &buffs = {}, const std::string &comment = "")
      : _name(name), _buffs(buffs), _comment(comment) {}

  // Getters
  const std::string &getName() const { return _name; }
  const std::vector<Buff> &getBuffs() const { return _buffs; }
  const std::string &getComment() const { return _comment; }
};

#endif
