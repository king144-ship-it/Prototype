#pragma once

#include<SFML/Graphics.hpp>

#include "Board.hpp"
#include "WordProcessor.hpp"
#include "LockManager.hpp"

struct MoveResult{

    int tilesMoved = 0;
    int lockX = -1;
    int lockY = -1;
    bool blockedByLock = false;
};

class Player{
public:
    Player() = default;

    void setPosition(int x, int y);
    int getX() const;
    int getY() const;

    MoveResult move(Direction direction, int distance, const Board& board, const LockManager& lockManager);

    void render(sf::RenderWindow& widnow, int tilesize, float offsetX, float offsetY) const;

private:
    int x_ = 0;
    int y_ = 0;
};