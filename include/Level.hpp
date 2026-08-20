#pragma once

#include<string>
#include<vector>
#include"Direction.hpp"

struct Rule{
    char from;
    char to;
    Direction direction;
};

struct LockDefinition{
    int x;
    int y;

    int minLength;
    int maxLength;

    char minFirstLetter;
    char maxFirstLetter;

};

struct Level{
    std::string name;
    int width;
    int height;
    int playerStartX;
    int playerStartY;
    int goalX;
    int goalY;

    std::vector<std::string> rows;
    std::vector<LockDefinition> locks;
    std::vector<Rule> rules;

    bool isValid() const;
};