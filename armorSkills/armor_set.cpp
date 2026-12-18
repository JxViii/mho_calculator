#include "armor_set.hpp"

ArmorSet::ArmorSet(const std::string &name, const std::vector<ArmorSetEntry> &entries,
                   const std::string &comment)
    : _name(name), _entries(entries), _comment(comment) {}

// Getters
const std::string &ArmorSet::getName() const { return _name; }
const std::vector<ArmorSetEntry> &ArmorSet::getEntries() const { return _entries; }
const std::string &ArmorSet::getComment() const { return _comment; }
