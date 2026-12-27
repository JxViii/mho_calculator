#ifndef INSIGHT_HPP
#define INSIGHT_HPP

#include <string>
#include <vector>

#include "helpers/buff.hpp"

/*
 * One insight (constellation). Works like an exclusive trait: it can add buffs to each hit and keep its own state
 *   Simple ones are just data, the default functions handle their buffs (any timing, stacks included):
 *     Insight("Ultimate damage +34%", cost, {Buff(34, External, SkillType::Ultimate)}, "comment")
 *   Ones with their own mechanic derive from Insight and override the functions they need (like GaugeDrop)
 */
class Insight
{
  protected:
    std::string _name;
    int _cost;
    std::vector<Buff> _buffs;
    bool _active = false; //* active or not
    std::string _comment; //* opt note

  public:
    Insight(const std::string &name, int cost, const std::vector<Buff> &buffs = {}, const std::string &comment = "")
        : _name(name), _cost(cost), _buffs(buffs), _comment(comment) {}
    virtual ~Insight() {}

    // Getters
    const std::string &getName() const { return _name; }
    int getCost() const { return _cost; }
    const std::vector<Buff> &getBuffs() const { return _buffs; }
    bool getActive() const { return _active; }
    const std::string &getComment() const { return _comment; }
    void setActive(bool state) { _active = state; }

    virtual void modifier() const; //* For modifying a set value
    virtual void addBuffs(std::vector<Buff> &buffs) const; //* adds its own buffs
    virtual void nextHit(const Attack &a, const Skill &s); //* updates its Triggered / Next buffs (s.getType(), s.getName() if needed)
    virtual void reset(); //* their stacks back to 0
    virtual std::string status() const; //* name, cost and stacks, "Name - 4 (2/3 stacks)"
};

#endif
