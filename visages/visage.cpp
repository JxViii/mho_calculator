#include "visage.hpp"

// Constructors
Visage::Visage(const std::string &name, int cost, float core_elem_buff, float core_phy_buff,
               float elem_pct_buff, float phy_pct_buff, float aff_buff, const std::string &comment)
    : _name(name), _cost(cost), _core_elem_buff(core_elem_buff), _core_phy_buff(core_phy_buff),
      _elem_pct_buff(elem_pct_buff), _phy_pct_buff(phy_pct_buff), _aff_buff(aff_buff), _comment(comment)
{
}

// Getters
const std::string &Visage::getName() const { return _name; }
int Visage::getCost() const { return _cost; }
float Visage::getElemPctBuff() const { return _elem_pct_buff; }
float Visage::getPhyPctBuff() const { return _phy_pct_buff; }
float Visage::getAffBuff() const { return _aff_buff; }
float Visage::getCoreElemBuff() const { return _core_elem_buff; }
float Visage::getCorePhyBuff() const { return _core_phy_buff; }
const std::string &Visage::getComment() const { return _comment; }
