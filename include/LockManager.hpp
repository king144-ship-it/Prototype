#pragma once

#include<string>
#include<vector>
#include<unordered_set>

#include "Level.hpp"
#include "WordProcessor.hpp"

struct Lock{
    int x;
    int y;

    char requiredFirstLetter;
    int requiredLength;

    bool isUnlocked = false;
};

class LockManager{
public:
    LockManager() = default;

    void initialize(const LockDefinition& def, const std::unordered_set<std::string>& wordList, const std::unordered_set<std::string>& usedWords);

    void reset();
    
    bool tryUnlock(int x, int y, const WordResult& word);

    bool isUnlocked(int x, int y) const;

    bool hasLock(int x, int y) const;

    bool hasValidUnusedWord(const Lock& lock, const std::unordered_set<std::string>& wordList, const std::unordered_set<std::string>& usedWords) const;

    std::string describeLockAt(int x, int y) const;

private:
    std::vector<Lock> locks_;

    Lock* findLock(int x, int y);
    const Lock* findLock(int x, int y) const;
};