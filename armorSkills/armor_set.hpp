#ifndef ARMOR_SET_HPP
#define ARMOR_SET_HPP

#include <string>
#include <vector>

//* One armor skill of a set, by name and level. The name is looked up in armor_skills::ALL
//* when the set is loaded, so the sets don't depend on the order the lists are initialised in
struct ArmorSetEntry
{
  std::string skill;
  int level;
};

class ArmorSet
{
  private:
    std::string _name;
    std::vector<ArmorSetEntry> _entries;
    std::string _comment; //* optional note shown in the menu

  public:
    //*   ArmorSet("Name", {{"Skill", level}, {"Skill 2", level}}, "comment")
    ArmorSet(const std::string &name, const std::vector<ArmorSetEntry> &entries,
             const std::string &comment = "");

    // Getters
    const std::string &getName() const;
    const std::vector<ArmorSetEntry> &getEntries() const;
    const std::string &getComment() const;
};

#endif // ARMOR_SET_HPP
