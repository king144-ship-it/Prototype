#pragma once

#include<vector>
#include<unordered_set>
#include<string>

#include "Direction.hpp"
#include "Level.hpp"

struct WordResult{
    bool valid = false;
    std::string normalizedWord;
    Direction direction = Direction::NONE;
    int distance = 0;
    std::string errorMessage;
};

std::string directionToString(Direction direction);

class WordProcessor{
public:
    WordProcessor() = default;

    void setWordList(std::unordered_set<std::string> words);
    void addWord(const std::string& normalized);
    void resetUsedWords();

    std::string normalize(const std::string& word) const;
    const std::unordered_set<std::string>& getWordList() const;
    const std::unordered_set<std::string>& getUsedWords() const;

    bool isKnownWord(const std::string& normalizeWord) const;
    bool alreadyExists(const std::string& normalizeWord) const;

    Direction directionForLetter(char letter, const std::vector<Rule>& rules) const;

    WordResult process(const std::string& rawInput, const std::vector<Rule>& rules);

private:
    std::unordered_set<std::string> wordList_;
    std::unordered_set<std::string> usedWord_;

};
