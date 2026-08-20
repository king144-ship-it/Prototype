#include "WordProcessor.hpp"

#include<cctype>
#include<utility>

std::string directionToString(Direction direction)
{
    switch (direction)
    {
        case Direction::UP:    return "UP";
        case Direction::DOWN:  return "DOWN";
        case Direction::LEFT:  return "LEFT";
        case Direction::RIGHT: return "RIGHT";
        default:               return "NONE";
    }
}

void WordProcessor::setWordList(std::unordered_set<std::string> words){
    wordList_ = std::move(words);
}

void WordProcessor::addWord(const std::string& normalized){
    usedWord_.insert(normalized);
}

void WordProcessor::resetUsedWords(){
    usedWord_.clear();
}

std::string WordProcessor::normalize(const std::string& word) const{
    std::string result;
    result.reserve(word.size());

    for(char c : word){
        if(std::isalpha(static_cast<unsigned char>(c))){
            result += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }

    return result;
}

const std::unordered_set<std::string>& WordProcessor::getWordList() const{
    return wordList_;
}

const std::unordered_set<std::string>& WordProcessor::getUsedWords() const{
    return usedWord_;
}

bool WordProcessor::isKnownWord(const std::string& normalizeWord) const{
    return wordList_.find(normalizeWord) != wordList_.end();
}

bool WordProcessor::alreadyExists(const std::string& normalizeWord) const{
    return usedWord_.find(normalizeWord) != usedWord_.end();
}

Direction WordProcessor::directionForLetter(char letter, const std::vector<Rule>& rules) const{

    for(const Rule& rule : rules){

        if(letter >= rule.from && letter <= rule.to){
            return rule.direction;
        }
    }

    return Direction::NONE;
}

WordResult WordProcessor::process(const std::string& rawInput, const std::vector<Rule>& rules){
    WordResult result;

    if(rawInput.empty()){
        result.valid = false;
        result.errorMessage = "Type a word before pressing ENTER.";
        return result;
    }

    std::string normalized = normalize(rawInput);

    if(normalized.empty()){
    result.valid = false;
    result.errorMessage = "Enter a word containing letters.";
    return result;
    }

    if(!isKnownWord(normalized)){
        result.valid = false;
        result.errorMessage = "\"" + normalized + "\" is not in the word list.";
        return result;
    }

    if(alreadyExists(normalized)){
        result.valid = false;
        result.errorMessage = "\"" + normalized + "\" has already been used.";
        return result;
    }

    Direction direction = directionForLetter(normalized[0], rules);

    if(direction ==  Direction::NONE){
        result.valid = false;
        result.errorMessage = "No movement rule covers the letter '" + std::string(1, normalized[0]) + "'.";
        return result;
    }

    result.valid = true;
    result.normalizedWord = normalized;
    result.direction = direction;
    result.distance = static_cast<int>(normalized.size());
    
    addWord(normalized);

    return result;
}