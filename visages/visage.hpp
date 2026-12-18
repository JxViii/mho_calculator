#ifndef VISAGES_HPP
#define VISAGES_HPP

#include <string>

class Visage
{
  private:
    std::string _name;
    int _cost;
    float _core_elem_buff;
    float _core_phy_buff;
    float _elem_pct_buff;
    float _phy_pct_buff;
    float _aff_buff;
    float _dmg_pct_buff;
    std::string _comment; //* optional note shown in the menu

  public:
    // Constructors (name and cost are required, every buff is optional, default 0, comment default empty)
    //*   Visage("Name", cost, core_elem_buff, core_phy_buff, elem_pct_buff, phy_pct_buff, aff_buff, "comment")
    Visage(const std::string &name, int cost, float core_elem_buff = 0.0f, float core_phy_buff = 0.0f,
           float elem_pct_buff = 0.0f, float phy_pct_buff = 0.0f, float aff_buff = 0.0f,
           const std::string &comment = "");

    // Getters
    const std::string &getName() const;
    int getCost() const;
    float getElemPctBuff() const;
    float getPhyPctBuff() const;
    float getAffBuff() const;
    float getCoreElemBuff() const;
    float getCorePhyBuff() const;
    const std::string &getComment() const;
};

#endif
