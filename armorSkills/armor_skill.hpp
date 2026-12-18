#ifndef ARMOR_HPP
#define ARMOR_HPP

#include <string>
#include <vector>

//! TODO: Implement to menu: Armor skills are not implemented in the menu yet, so they are not used in the calculations yet

// armor_skill.hpp
class ArmorLevel
{
  private:
    int _dmg_pct = 0;      //* dmg% acumulado en este nivel
    int _elem_dmg_pct = 0; //* elem dmg% acumulado en este nivel

  public:
  ArmorLevel(int dmg_pct = 0, int elem_dmg_pct = 0);
    int getDmgPct() const;
    int getElemDmgPct() const;

};

class ArmorSkill
{
  private:
    std::string _name;
    std::vector<ArmorLevel> _levels; //* _levels[0] = nivel 1
    std::string _comment;

  public:
    ArmorSkill(const std::string &name, const std::vector<ArmorLevel> &levels,
               const std::string &comment = "");

    // Getters
    const std::string &getName() const;
    const std::string &getComment() const;
    int maxLevel() const;                 //* _levels.size()
    int getDmgPct(int level) const;       //* level 0 -> 0, fuera de rango -> se recorta
    int getElemDmgPct(int level) const;
    ArmorLevel at(int level) const;
};

#endif // ARMOR_HPP