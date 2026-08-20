#include "DataLoader.hpp"

#include <cctype>
#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace{
    
    Direction directionFromString(const std::string& text){
        if (text == "UP")    return Direction::UP;
        if (text == "DOWN")  return Direction::DOWN;
        if (text == "LEFT")  return Direction::LEFT;
        if (text == "RIGHT") return Direction::RIGHT;

        throw std::runtime_error("Unknown direction \"" + text + "\" in rules.json");
    }

    char firstCharOf(const std::string& text, const std::string& fieldName){
        if(text.empty()){
            throw std::runtime_error("Field '" + fieldName + "' must not be empty.");
        }
        return static_cast<char>(std::toupper(static_cast<unsigned char>(text[0])));
    }

    json parseJsonFile(const std::string& path, const std::string& description){
        std::ifstream file(path);

        if(!file.is_open()){
            throw std::runtime_error("Could not open " + description + ": " + path);
        }

        json data;
        file >> data;

        return data;
    }
}

namespace DataLoader{

    Config loadConfig(const std::string& path){
        json data = parseJsonFile(path, "Config file");

        Config config;
        if(data.contains("Window") && data.at("Window").contains("width")) config.windowWidth = data.at("Window").at("width").get<unsigned int>();
        if(data.contains("Window") && data.at("Window").contains("height")) config.windowHeight = data.at("Window").at("height").get<unsigned int>();
        if(data.contains("Window") && data.at("Window").contains("title")) config.windowTitle = data.at("Window").at("title").get<std::string>();
        if(data.contains("title_size")) config.tilesize = data.at("title_size").get<int>();
        if(data.contains("fps")) config.fps = data.at("fps").get<int>();

        return config;
    }

    std::unordered_set<std::string> loadWords(const std::string& path){
        json data = parseJsonFile(path, "words file");

        if(!data.is_array()){
            throw std::runtime_error("words.json must contain a JSON array.");
        }

        std::unordered_set<std::string> words;

        for(const auto& wordValue : data){

            std::string word = wordValue.get<std::string>();

            for(char& c: word){
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }

            words.insert(word);
        }

        if(words.empty()){
            throw std::runtime_error("words.json contains no words.");
        }

        return words;
    }

    std::vector<Level> loadLevels(const std::string& path){
        json data = parseJsonFile(path, "levels file");

        if(!data.contains("levels") || !data.at("levels").is_array()){
            throw std::runtime_error("levels.json must contain a 'levels' array.");
        }

        std::vector<Level> levels;

        for(const auto& levelData : data.at("levels")){
            Level level;

            level.name = levelData.at("name").get<std::string>();
            level.width = levelData.at("width").get<int>();
            level.height = levelData.at("height").get<int>();
            
            if(level.width <= 0 || level.height <= 0){
                throw std::runtime_error("Level " + level.name + " has invalid dimensions.");
            }

            level.playerStartX = levelData.at("playerStart").at("x").get<int>();
            level.playerStartY = levelData.at("playerStart").at("y").get<int>();

            level.goalX = levelData.at("goal").at("x").get<int>();
            level.goalY = levelData.at("goal").at("y").get<int>();

            for(const auto& rowValue : levelData.at("map")){
                level.rows.push_back(rowValue.get<std::string>());
            }

            if(static_cast<unsigned int>(level.rows.size()) != level.height){
                throw std::runtime_error("Level '" + level.name + "' row count does not match height.");
            }

            for(const std::string& row : level.rows){
                if(static_cast<unsigned int>(row.length()) != level.width){
                    throw std::runtime_error("Level '" + level.name + "' has a row with incorrect width.");
                }
            }

            for(const auto& ruleData : levelData.at("rules")){

                Rule rule;
                rule.from = firstCharOf(ruleData.at("from").get<std::string>(), "rule.from");
                rule.to = firstCharOf(ruleData.at("to").get<std::string>(), "rule.to");
                rule.direction = directionFromString(ruleData.at("direction").get<std::string>());

                level.rules.push_back(rule);
            }

            if(levelData.contains("locks")){

                for(const auto& lockData : levelData.at("locks")){

                    LockDefinition lockDef;
                    lockDef.x = lockData.at("position").at("x").get<int>();
                    lockDef.y = lockData.at("position").at("y").get<int>();

                    if(lockDef.x >= level.width || lockDef.y >= level.height){
                        throw std::runtime_error("Level '" + level.name + "' has invalid lock position.");
                    }

                    lockDef.minFirstLetter = firstCharOf(lockData.at("min_first_letter").get<std::string>(), "locks.min_first_letter");
                    lockDef.maxFirstLetter = firstCharOf(lockData.at("max_first_letter").get<std::string>(), "locks.max_first_letter");

                    if (lockDef.minFirstLetter > lockDef.maxFirstLetter)
                    {
                        throw std::runtime_error(
                            "Level '" + level.name +
                            "' has an invalid first-letter range."
                        );
                    }

                    lockDef.minLength = lockData.at("required_min_length").get<int>();
                    lockDef.maxLength = lockData.at("required_max_length").get<int>();

                    if (lockDef.minLength > lockDef.maxLength)
                    {
                        throw std::runtime_error(
                            "Level '" + level.name +
                            "' has a lock with invalid length range."
                        );
                    }

                    if(level.rows[static_cast<std::size_t>(lockDef.y)][static_cast<std::size_t>(lockDef.x)] == '#'){
                        throw std::runtime_error("Level '" + level.name + "' lock position is a wall.");
                    }

                    level.locks.push_back(lockDef);
                }
            }

            bool startInside = level.playerStartX >= 0 && level.playerStartX < level.width &&
                            level.playerStartY >= 0 && level.playerStartY < level.height;
            
            if(!startInside){
                throw std::runtime_error("Level '" + level.name + "' has the player start position outside the board.");
            }

            bool goalInside = level.goalX >= 0 && level.goalX < level.width && level.goalY >= 0 && level.goalY < level.height;

            if(!goalInside){
                throw std::runtime_error("Level '" + level.name + "' has the goal position outside the board.");
            }

            if(level.rows[static_cast<std::size_t>(level.playerStartY)][static_cast<std::size_t>(level.playerStartX)] == '#'){
                throw std::runtime_error("Level '" + level.name + "' player start position is a wall.");
            }

            if(level.rows[static_cast<std::size_t>(level.goalY)][static_cast<std::size_t>(level.goalX)] == '#'){
                throw std::runtime_error("Level '" + level.name + "' goal position is a wall.");
            }

            levels.push_back(level);
        }

        if(levels.empty()){
            throw std::runtime_error("levels.json must contain at least one level.");
        }

        return levels;        
    }
}