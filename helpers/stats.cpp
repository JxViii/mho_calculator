#include "stats.hpp"

// Constructors
Stats::Stats()
    : _ad(0), _elem_ad(0), _aff(0.0f), _elem_crit_percentage(0.0f), _elem_percentage(0.0f),
      _dmg_percentage(0.0f), _phys_percentage(0.0f), _food_dmg_percentage(0), _apx_level(0)
{
}

Stats::Stats(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage)
    : _ad(ad), _elem_ad(elem_ad), _aff(aff), _elem_crit_percentage(elem_crit_percentage), _elem_percentage(elem_percentage),
      _dmg_percentage(0.0f), _phys_percentage(0.0f), _food_dmg_percentage(0), _apx_level(0)
{
}

// Getters
int Stats::getAd() const { return _ad; }
int Stats::getElemAd() const { return _elem_ad; }
float Stats::getAff() const { return _aff; }
float Stats::getElemCrit() const { return _elem_crit_percentage; }
float Stats::getElemPercentage() const { return _elem_percentage; }
float Stats::getDmgPercentage() const { return _dmg_percentage; }
float Stats::getPhysPercentage() const { return _phys_percentage; }
int Stats::getFoodDmgPercentage() const { return _food_dmg_percentage; }
int Stats::getApxLevel() const { return _apx_level; }

// Setters
void Stats::setAd(int ad) { _ad = ad; }
void Stats::setElemAd(int elem_ad) { _elem_ad = elem_ad; }
void Stats::setAff(float aff) { _aff = aff; }
void Stats::setElemCrit(float elem_crit_percentage) { _elem_crit_percentage = elem_crit_percentage; }
void Stats::setElemPercentage(float elem_percentage) { _elem_percentage = elem_percentage; }
void Stats::setDmgPercentage(float dmg_percentage) { _dmg_percentage = dmg_percentage; }
void Stats::setPhysPercentage(float phys_percentage) { _phys_percentage = phys_percentage; }
void Stats::setFoodDmgPercentage(int food_dmg_percentage) { _food_dmg_percentage = food_dmg_percentage; }
void Stats::setApxLevel(int apx_level) { _apx_level = apx_level; }

// Add functions
void Stats::addAd(int ad) { _ad += ad; }
void Stats::addElemAd(int elem_ad) { _elem_ad += elem_ad; }
void Stats::addAff(float aff) { _aff += aff; }
