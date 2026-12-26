#include "stats_file.hpp"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <limits>
#include <sstream>

namespace fs = std::filesystem;

namespace
{
  std::string trim(const std::string &s)
  {
    const auto b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos)
      return "";
    const auto e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
  }

  std::string lower(std::string s)
  {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
  }

  //* Parses the whole string as a number in [min, max]
  template <typename T>
  bool parse(const std::string &text, T &out, T min, T max)
  {
    std::istringstream in(text);
    char extra;
    return in >> out && !(in >> extra) && out >= min && out <= max;
  }
}

namespace statsFile
{
  std::vector<std::string> list()
  {
    std::vector<std::string> files;
    std::error_code ec;
    if (!fs::is_directory(DIR, ec))
      return files;

    for (const auto &entry : fs::directory_iterator(DIR, ec))
      if (entry.is_regular_file() && entry.path().extension() == ".txt")
        files.push_back(entry.path().string());

    std::sort(files.begin(), files.end());
    return files;
  }

  std::optional<Stats> load(const std::string &path, std::string &error)
  {
    std::ifstream file(path);
    if (!file)
    {
      error = "can't open " + path;
      return std::nullopt;
    }

    constexpr float FMAX = std::numeric_limits<float>::max();
    constexpr int IMAX = std::numeric_limits<int>::max();

    Stats s;
    std::string line;
    int n = 0;
    while (std::getline(file, line))
    {
      ++n;
      const auto hash = line.find('#');
      if (hash != std::string::npos)
        line.erase(hash);
      line = trim(line);
      if (line.empty())
        continue;

      const auto eq = line.find('=');
      if (eq == std::string::npos)
      {
        error = "line " + std::to_string(n) + ": expected \"name = value\"";
        return std::nullopt;
      }
      const std::string key = lower(trim(line.substr(0, eq)));
      const std::string val = trim(line.substr(eq + 1));

      int i = 0;
      float f = 0;
      bool ok = true;
      if (key == "attack")
        ok = parse(val, i, 0, IMAX) && (s.setAd(i), true);
      else if (key == "elemental_attack")
        ok = parse(val, i, 0, IMAX) && (s.setElemAd(i), true);
      else if (key == "affinity")
        ok = parse(val, f, -100.0f, 100.0f) && (s.setAff(f), true);
      else if (key == "elemental_crit")
        ok = parse(val, f, 0.0f, FMAX) && (s.setElemCrit(f), true);
      else if (key == "elemental_pct")
        ok = parse(val, f, -FMAX, FMAX) && (s.setElemPercentage(f), true);
      else if (key == "dmg_pct")
        ok = parse(val, f, -FMAX, FMAX) && (s.setDmgPercentage(f), true);
      else if (key == "physical_pct")
        ok = parse(val, f, -FMAX, FMAX) && (s.setPhysPercentage(f), true);
      else if (key == "food_pct")
        ok = parse(val, i, 0, IMAX) && (s.setFoodDmgPercentage(i), true);
      else if (key == "apex_level")
        ok = parse(val, i, 0, IMAX) && (s.setApxLevel(i), true);
      else
      {
        error = "line " + std::to_string(n) + ": unknown stat \"" + key + "\"";
        return std::nullopt;
      }

      if (!ok)
      {
        error = "line " + std::to_string(n) + ": invalid value \"" + val + "\" for " + key;
        return std::nullopt;
      }
    }
    return s;
  }
}
