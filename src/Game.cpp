#include "Game.hpp"

#include<cctype>
#include<stdexcept>
#include<optional>

Game::Game(){

    loadData();

    window_.create(sf::VideoMode({config_.windowWidth, config_.windowHeight}), config_.windowTitle);
    window_.setFramerateLimit(static_cast<unsigned int>(config_.fps));

    loadFont();
    loadLevel(0);
}

void Game::loadData(){

    config_ = DataLoader::loadConfig("data/config.json");
    wordProcessor_.setWordList(DataLoader::loadWords("data/words.json"));
    levels_ = DataLoader::loadLevels("data/levels.json");

    if(levels_.empty()){
        throw std::runtime_error("No levels found in data/levels.json");
    }
}

void Game::loadFont(){
    
    if(font_.openFromFile("assets/fonts/arial.ttf")){
        return;
    }

#ifdef _WIN32
    if(font_.openFromFile("C:/Windows/Fonts/arial.ttf")){
        return;
    }
#endif

    throw std::runtime_error("Could not load a font. Place a .ttf file at assets/fonts/arial.ttf");
}

void Game::loadLevel(std::size_t levelIndex){
    currentLevelIndex = levelIndex;
    currentLevel_ = levels_[currentLevelIndex];

    board_.loadFromLevel(currentLevel_);
    player_.setPosition(currentLevel_.playerStartX, currentLevel_.playerStartY);

    wordProcessor_.resetUsedWords();
    lockManager_.reset();

    

    currentInput_.clear();
    statusMessage_.clear();
    lastWord_.clear();
    lastDirection_ = Direction::NONE;
    lastDistance_ = 0;

    checkAdjacentLocks();
}

void Game::run(){

    while(window_.isOpen()){
        ProcessEvents();
        update();
        render();
    }
}

void Game::ProcessEvents(){
    
    while(const std::optional<sf::Event> event = window_.pollEvent()){

        if(event->is<sf::Event::Closed>()){
            window_.close();
        }
        else if(const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()){
            handleKeyPressed(*keyPressed);
        }
        else if(const auto* textEntered = event->getIf<sf::Event::TextEntered>()){
            handleTextInput(textEntered->unicode);
        }
    }
}

void Game::handleKeyPressed(const sf::Event::KeyPressed& key){

    if(state_ == GameState::Start){
        if(key.code == sf::Keyboard::Key::Enter){
            state_ = GameState::Playing;
        }
        return;
    }

    if(state_ == GameState::Won){
        if(key.code == sf::Keyboard::Key::Enter){
            goToNextLevel();
        }
        else if(key.code == sf::Keyboard::Key::F5){
            restartLevel();
            state_ = GameState::Playing;
        }
        return;
    }

    //State=>Playing
    if(key.code == sf::Keyboard::Key::Enter){
        submitWord();
    }
    else if(key.code == sf::Keyboard::Key::Backspace){
        if(!currentInput_.empty()){
            currentInput_.pop_back();
        }
    }
    else if(key.code == sf::Keyboard::Key::Escape){
        currentInput_.clear();
        statusMessage_.clear();
    }
    else if(key.code == sf::Keyboard::Key::F5){
        restartLevel();
        ignoreNextInput_ = true;
    }
}

void Game::handleTextInput(char32_t unicode){

    if(ignoreNextInput_){
        ignoreNextInput_ = false;
        return;
    }

    if(state_ != GameState::Playing){
        return;
    }

    if(unicode >= 32 && unicode < 128){
        char c = static_cast<char>(unicode);

        if(std::isalpha(static_cast<unsigned char>(c)) && currentInput_.size() < 20){
            currentInput_ += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }
}

void Game::update(){
    //later for development
}

void Game::submitWord(){
    WordResult result = wordProcessor_.process(currentInput_, currentLevel_.rules);

    if(!result.valid){
        statusMessage_ = result.errorMessage;
        currentInput_.clear();
        return;
    }

    lastWord_ = result.normalizedWord;
    lastDirection_ = result.direction;
    lastDistance_ = result.distance;
    statusMessage_.clear();
    currentInput_.clear();

    int remainingDistance = result.distance;

    MoveResult moveResult = player_.move(result.direction, remainingDistance, board_, lockManager_);
    remainingDistance -= moveResult.tilesMoved;

    if(moveResult.blockedByLock){

        bool unlocked = lockManager_.tryUnlock(moveResult.lockX, moveResult.lockY, result);

        if(unlocked){
            player_.move(result.direction, remainingDistance, board_, lockManager_);
        }else{
            statusMessage_ = lockManager_.describeLockAt(moveResult.lockX, moveResult.lockY);
        }
    }

    checkAdjacentLocks();

    if(player_.getX() == currentLevel_.goalX && player_.getY() == currentLevel_.goalY){
        state_ = GameState::Won;
    }
}

void Game::restartLevel(){
    loadLevel(currentLevelIndex);
}

void Game::goToNextLevel(){
    if(currentLevelIndex + 1 < levels_.size()){
        loadLevel(currentLevelIndex + 1);
        state_ = GameState::Playing;
    }else{
        statusMessage_= "All levels are completed!";
    }
}

void Game::checkAdjacentLocks(){
    static const int dx[4] = {0, 0, -1, 1};
    static const int dy[4] = {-1, 1, 0, 0};

    int px = player_.getX();
    int py = player_.getY();

    for(int i = 0; i < 4; ++i){
        int ndx = px + dx[i];
        int ndy = py + dy[i];

        if(!board_.isInside(ndx, ndy) || board_.isWall(ndx, ndy)){
            continue;
        }

        for(const LockDefinition& lockDef : currentLevel_.locks){
            if(lockDef.x == ndx && lockDef.y == ndy){
                lockManager_.initialize(lockDef, wordProcessor_.getWordList(), wordProcessor_.getUsedWords());
                break;
            }
        }
    }
}

void Game::render(){
    window_.clear(sf::Color(20, 20, 30));

    switch(state_){
        case GameState::Start:
            renderStartScreen();
            break;
        case GameState::Playing:
            renderPlayingScreen();
            break;
        case GameState::Won:
            renderWonScreen();
            break;
    }

    window_.display();
}

void Game::renderStartScreen(){
    drawText("WordMove", 320.f, 180.f, 48, sf::Color::White);
    drawText("Type a valid English word and press ENTER to move.", 200.f, 280.f, 20, sf::Color(200, 200, 200));
    drawText("Its first letter sets the direction, its length sets the distance.", 150.f, 310.f, 20, sf::Color(200, 200, 200));
    drawText("Press ENTER to Start", 320.f, 400.f, 24, sf::Color::Yellow);
}

void Game::renderPlayingScreen(){
    int tilesize = config_.tilesize;

    float boardWidthPx = static_cast<float>(board_.getWidth() * tilesize);
    float boardHeightPx = static_cast<float>(board_.getHeight() * tilesize);

    float offsetX = (static_cast<float>(config_.windowWidth) - boardWidthPx) / 2.f;
    float offsetY = 30.f;

    board_.render(window_, tilesize, offsetX, offsetY);

    sf::RectangleShape goal({static_cast<float>(tilesize) - 10.f, static_cast<float>(tilesize) - 10.f});
    goal.setFillColor(sf::Color(80, 200, 120));
    goal.setPosition({offsetX + static_cast<float>(currentLevel_.goalX * tilesize) + 5.f, offsetY + static_cast<float>(currentLevel_.goalY * tilesize) + 5.f});
    window_.draw(goal);

    for(const LockDefinition& lockDef : currentLevel_.locks){
        if(lockManager_.isUnlocked(lockDef.x, lockDef.y)){
            sf::RectangleShape indicator({static_cast<float>(tilesize) - 10.f, static_cast<float>(tilesize) - 10.f});
            indicator.setFillColor(sf::Color(60, 180, 90));
            indicator.setPosition({offsetX + static_cast<float>(lockDef.x * tilesize) + 5.f,
                                    offsetY + static_cast<float>(lockDef.y * tilesize) + 5.f});
            window_.draw(indicator);
        }
    }

    player_.render(window_, tilesize, offsetX, offsetY);

    float uiY = offsetY + boardHeightPx + 20.f;

    drawText("Level: " + currentLevel_.name, offsetX, uiY, 20, sf::Color::White);
    drawText("Input: " + currentInput_, offsetX, uiY + 28.f, 22, sf::Color::Yellow);

    std::string lastWordLine = "Last word: " + (lastWord_.empty() ? std::string("-") : lastWord_);
    drawText(lastWordLine, offsetX, uiY + 58.f, 18, sf::Color(200, 200, 200));

    int px = player_.getX();
    int py = player_.getY();

    static const int dx[4] = {0, 0, -1, 1};
    static const int dy[4] = {-1, 1, 0, 0};

    for(int i = 0; i < 4; ++i){

        int lockX = px + dx[i];
        int lockY = py + dy[i];

        if(lockManager_.hasLock(lockX, lockY) && !lockManager_.isUnlocked(lockX, lockY))
        {
            std::string condition = "Adjacent Lock: " + lockManager_.describeLockAt(lockX, lockY);

            drawText(condition, offsetX, uiY + 112.f, 18, sf::Color(255, 180, 80));

            break;
        }
    }

    std::string lastMoveLine = "Direction: " + directionToString(lastDirection_) + "   Distance: " + std::to_string(lastDistance_);
    drawText(lastMoveLine, offsetX, uiY + 82.f, 18, sf::Color(200, 200, 200));

    if(!statusMessage_.empty()){
        drawText(statusMessage_, offsetX, uiY + 142.f, 18, sf::Color(255, 120, 120));
    }
}

void Game::renderWonScreen(){
    if(currentLevelIndex + 1 < levels_.size()){
        drawText("Level Complete!", 320.f, 250.f, 36, sf::Color::Green);
        drawText("Press ENTER for next level", 300.f, 320.f, 22, sf::Color::White);
        drawText("Press F5 to restart", 300.f, 360.f, 22, sf::Color::White);
    } else {
        drawText("All levels completed!", 260.f, 250.f, 32, sf::Color::Green);
        drawText("Press F5 to restart this level", 250.f, 320.f, 22, sf::Color::White);
    }
}

void Game::drawText(const std::string& content, float x, float y, unsigned int size, const sf::Color& color){
    sf::Text text(font_, content, size);
    text.setFillColor(color);
    text.setPosition({x, y});
    window_.draw(text);
}