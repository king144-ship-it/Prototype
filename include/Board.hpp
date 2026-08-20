#pragma once

#include<vector>
#include<SFML/Graphics.hpp>
#include"Level.hpp"

enum class Tiletype{
    EMPTY,
    WALL,
    LOCK
};

class Board{
public:
    Board() = default;

    void loadFromLevel(const Level& level);

    bool isInside(int x, int y) const;
    bool isWall(int x, int y) const;
    bool isLock(int x, int y) const;

    int getWidth() const;
    int getHeight() const;

    void render(sf::RenderWindow& window, int tileSize, float offsetX, float offsetY) const;

private:
    int width_ = 0;
    int height_ = 0;
    std::vector<std::vector<Tiletype>> tile_;
};
