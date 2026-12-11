#ifndef MENU_HPP
#define MENU_HPP

#include <string>

namespace menu
{
  //* Main menu loop: choose character -> fill stats -> build combos -> list session combos
  //* If `stats_path` is given, that stats file is used for every new loadout instead of asking
  //* Returns the exit code (1 if the stats file can't be loaded)
  int run(const std::string &stats_path = "");
}

#endif
