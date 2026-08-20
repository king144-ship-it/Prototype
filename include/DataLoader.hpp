#pragma once

#include <string>
#include <unordered_set>
#include <vector>

#include "Level.hpp"
#include "WordProcessor.hpp"

struct Config{
    unsigned int windowWidth = 1000;
    unsigned int windowHeight = 800;
    std::string windowTitle = "WordMove";
    int tilesize = 64;
    int fps = 60;
};

namespace DataLoader{
    Config loadConfig(const std::string& path);
    std::unordered_set<std::string> loadWords(const std::string& path);
    std::vector<Level> loadLevels(const std::string& path);
}