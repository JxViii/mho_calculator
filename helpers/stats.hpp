#ifndef STATS_HPP
#define STATS_HPP

class Stats
{
private:
  //* Visible in game
  int _ad;
  int _elem_ad;
  float _aff;
  float _elem_crit_percentage;
  float _elem_percentage;

  //* Hidden
  float _phys_percentage; //* physical dmg%, boosts the physical part only
  //! Outside Factors
  int _food_dmg_percentage;
  int _apx_level; //* Apex Traveler level, 0 = none (bonus in mhoMath::apex_bonus)

public:
  // Constructors
  Stats();
  Stats(int ad, int elem_ad, float aff, float elem_crit_percentage, float elem_percentage);

  // Getters
  int getAd() const;
  int getElemAd() const;
  float getAff() const;
  float getElemCrit() const;
  float getElemPercentage() const;
  float getPhysPercentage() const;
  int getFoodDmgPercentage() const;
  int getApxLevel() const;

  // Setters
  void setAd(int ad);
  void setElemAd(int elem_ad);
  void setAff(float aff);
  void setElemCrit(float elem_crit_percentage);
  void setElemPercentage(float elem_percentage);
  void setPhysPercentage(float phys_percentage);
  void setFoodDmgPercentage(int food_dmg_percentage);
  void setApxLevel(int apx_level);
};

#endif
