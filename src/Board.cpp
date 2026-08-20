#include "Board.hpp"
#include<stdexcept>

void Board::loadFromLevel(const Level& level){
    width_ = level.width;
    height_ = level.height;
    
    //Create an empty board
    tile_.assign(static_cast<std::size_t>(height_), std::vector<Tiletype>(static_cast<std::size_t>(width_), Tiletype::EMPTY));
    
    //Initializing only the board
    for(int y = 0; y < height_; ++y){

        const std::string& row = level.rows[static_cast<std::size_t>(y)];

        for(int x = 0; x < width_; ++x){

            char c = row[static_cast<std::size_t>(x)];
            Tiletype type = (c=='#') ? Tiletype::WALL : Tiletype::EMPTY;
            tile_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = type;
        }
    }

    //Initializing the locks
    for(const LockDefinition& lock : level.locks){
        if(!isInside(lock.x, lock.y)){
            throw std::runtime_error("Lock Position (" + std::to_string(lock.x) +"," + std::to_string(lock.y) + ") is outside the board.");
        }
            
        if (isWall(lock.x, lock.y)){
            throw std::runtime_error("Lock Position (" + std::to_string(lock.x) + "," + std::to_string(lock.y) + ") is occupied by a wall.");
        }

        if(isLock(lock.x, lock.y)){
            throw std::runtime_error("Lock Position (" + std::to_string(lock.x) + "," + std::to_string(lock.y) + ") already has a lock.");
        }
        
        tile_[static_cast<std::size_t>(lock.y)][static_cast<std::size_t>(lock.x)] = Tiletype::LOCK;
        
    }
}

bool Board::isInside(int x, int y) const{
    
    return x >= 0 && y >= 0 && x < width_ && y < height_;
}

bool Board::isWall(int x, int y) const{
    if(!isInside(x,y)) return true;

    return tile_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] == Tiletype::WALL;
}

bool Board::isLock(int x, int y) const{
    if(!isInside(x,y)) return false;

    return tile_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] == Tiletype::LOCK;
}

int Board::getWidth() const{
    return width_;
}

int Board::getHeight() const{
    return height_;
}

void Board::render(sf::RenderWindow& window, int tilesize, float offsetX, float offsetY) const{

    sf::RectangleShape tile;
    tile.setSize({static_cast<float>(tilesize) - 2.f, static_cast<float>(tilesize) - 2.f});

    for(int y = 0; y < height_; ++y){
        for(int x = 0; x < width_; ++x){

            bool wall = tile_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] == Tiletype::WALL;
            bool lock = tile_[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] == Tiletype::LOCK;

            if(wall){
                tile.setFillColor(sf::Color(70, 70, 90));
            }else if(lock){
                tile.setFillColor(sf::Color(180, 60, 70));
            }else{
                tile.setFillColor(sf::Color(45, 45, 60));
            }

            float px = offsetX + x * tilesize + 1.f;
            float py = offsetY + y * tilesize + 1.f;
            tile.setPosition({px, py});

            window.draw(tile);
        }
    }
}