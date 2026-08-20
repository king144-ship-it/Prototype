#include "Player.hpp"


void Player::setPosition(int x, int y){
    x_ = x;
    y_ = y;
}

int Player::getX() const{
    return x_;
}

int Player::getY() const{
    return y_;
}

MoveResult Player::move(Direction direction, int distance, const Board& board, const LockManager& lockManager){
    MoveResult result;
    
    int dx = 0;
    int dy = 0;

    switch(direction){
        case Direction::UP:    dy = -1; break;
        case Direction::DOWN:  dy = 1;  break;
        case Direction::LEFT:  dx = -1; break;
        case Direction::RIGHT: dx = 1;  break;
        default:               return result;
    }

    for(int step = 0; step < distance; ++step){

        int nextX = x_ + dx;
        int nextY = y_ + dy;

        if(!board.isInside(nextX, nextY) || board.isWall(nextX, nextY)){
            break;
        }
        
        if(board.isLock(nextX, nextY) && !lockManager.isUnlocked(nextX, nextY)){
            result.blockedByLock = true;
            result.lockX = nextX;
            result.lockY = nextY;
            break;
        }

        x_ = nextX;
        y_ = nextY;
        result.tilesMoved++;
    }
    return result;
}

void Player::render(sf::RenderWindow& window, int tilesize, float offsetX, float offsetY) const{
    
    float size = static_cast<float>(tilesize) * 0.7f;

    sf::RectangleShape shape;
    shape.setSize({size, size});
    shape.setFillColor(sf::Color(240, 200, 60));
    shape.setOutlineColor(sf::Color(120, 90, 20));
    shape.setOutlineThickness(2.f);

    float px = offsetX + static_cast<float>(x_) * static_cast<float>(tilesize) + (static_cast<float>(tilesize) - size) / 2.f;
    float py = offsetY + static_cast<float>(y_) * static_cast<float>(tilesize) + (static_cast<float>(tilesize) - size) / 2.f;

    shape.setPosition({px, py});
    window.draw(shape);
}