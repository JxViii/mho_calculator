#include "menu.hpp"

#include <iostream>

//* Usage: ./mho                     -> asks for stats in the menu
//*        ./mho stats/midori.txt    -> uses that stats file for every new loadout
int main(int argc, char *argv[])
{
  if (argc > 2)
  {
    std::cerr << "Usage: " << argv[0] << " [stats_file.txt]\n";
    return 1;
  }
  return menu::run(argc == 2 ? argv[1] : "");
}
