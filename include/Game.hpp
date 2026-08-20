#pragma once

#include<string>
#include<unordered_map>
#include<vector>

#include<SFML/Graphics.hpp>

#include "Board.hpp"
#include "DataLoader.hpp"
#include "Level.hpp"
#include "LockManager.hpp"
#include "Player.hpp"
#include "WordProcessor.hpp"

enum class GameState{
    Start,
    Playing,
    Won
};


class Game{
public:
    Game();

    void run();

private:
    //setup
    void loadData();
    void loadFont();
    void loadLevel(std::size_t levelIndex);

    //Game Logic
    void ProcessEvents();
    void handleKeyPressed(const sf::Event::KeyPressed& key);
    void handleTextInput(char32_t unicode);
    void update();
    void render();

    //gameplay action
    void submitWord();
    void restartLevel();
    void goToNextLevel();
    void checkAdjacentLocks();

    //rendering
    void renderStartScreen();
    void renderPlayingScreen();
    void renderWonScreen();
    void drawText(const std::string& content, float x, float y, unsigned int size, const sf::Color& color);


    //types
    sf::RenderWindow window_;
    sf::Font font_;

    Config config_;

    std::vector<Level> levels_;

    std::size_t currentLevelIndex = 0;
    Level currentLevel_;

    Board board_;
    Player player_;
    WordProcessor wordProcessor_;
    LockManager lockManager_;

    GameState state_ = GameState::Start;

    std::string currentInput_;
    std::string lastWord_;
    Direction lastDirection_ = Direction::NONE;
    int lastDistance_ = 0;
    std::string statusMessage_;

    bool ignoreNextInput_ = false;
};
