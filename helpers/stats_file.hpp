#ifndef STATS_FILE_HPP
#define STATS_FILE_HPP

#include "stats.hpp"

#include <optional>
#include <string>
#include <vector>

//! Load stats from .txt files instead of typing them in the menu
//* File format (one stat per line, # starts a comment, missing stats are 0):
//*   attack = 1531
//*   elemental_attack = 1118
//*   affinity = 69.8
//*   elemental_crit = 11.7
//*   elemental_pct = 51.6
//*   dmg_pct = 2.36        (both parts)
//*   physical_pct = 12     (physical part only)
//*   food_pct = 0
//*   apex_level = 6
namespace statsFile
{
  inline const std::string DIR = "stats"; //* relative to where ./mho is run (the repo root)

  //* Every .txt in DIR, sorted by name. Empty if the folder doesn't exist
  std::vector<std::string> list();

  //* Reads a stats file. On failure returns nullopt and puts the reason in `error`
  std::optional<Stats> load(const std::string &path, std::string &error);
}

#endif
