#include "LockManager.hpp"

#include<string>
#include<vector>
#include<random>
#include<stdexcept>

void LockManager::initialize(const LockDefinition& def, const std::unordered_set<std::string>& wordList, const std::unordered_set<std::string>& usedWords){

    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());

    Lock* lock = findLock(def.x, def.y);

    if(lock != nullptr){
        //doesn't change unlocked lock condition
        if(lock->isUnlocked) return;
        //current cond is still valid
        if(hasValidUnusedWord(*lock, wordList, usedWords)) return;
    }


    if(wordList.empty()){
        throw std::runtime_error("Cannot initialize locks: no words are available.");
    }

    std::vector<std::string> candidates;

    for(const std::string& word : wordList){

        if(word.empty()){
            continue;
        }

        char firstLetter = word.front();
        int length = static_cast<int>(word.length());

        bool exists = usedWords.find(word) != usedWords.end();
            
        bool letterMatch = firstLetter >= def.minFirstLetter && firstLetter <= def.maxFirstLetter;

        bool lengthMatch = length >= def.minLength && length <= def.maxLength;

        if(!exists && letterMatch && lengthMatch){
            candidates.push_back(word);
        }
    }

    if(candidates.empty()){
        throw std::runtime_error("No valid words available for lock at (" +
            std::to_string(def.x) + "," + std::to_string(def.y) + ").");
    }

    std::uniform_int_distribution<std::size_t> distribution(0, candidates.size() - 1);
    const std::string& chosenWord = candidates[distribution(generator)];

    if(lock == nullptr){
        Lock newLock;

        newLock.x = def.x;
        newLock.y = def.y;

        newLock.requiredFirstLetter =
            chosenWord.front();

        newLock.requiredLength =
            static_cast<int>(chosenWord.length());

        newLock.isUnlocked = false;

        locks_.push_back(newLock);

    }else{

        lock->requiredFirstLetter =
            chosenWord.front();

        lock->requiredLength =
            static_cast<int>(chosenWord.length());

        lock->isUnlocked = false;
    }
}

void LockManager::reset(){
    locks_.clear();
}

bool LockManager::tryUnlock(int x, int y, const WordResult& word){
    Lock* lock = findLock(x, y);

    if(lock == nullptr){
        return false;
    }

    if(lock->isUnlocked){
        return true;
    }

    if(word.normalizedWord.empty()){
        return false;
    }

    char firstLetter = word.normalizedWord.front();

    if(firstLetter == lock->requiredFirstLetter && word.distance == lock->requiredLength){
        lock->isUnlocked = true;
        return true;
    }

    return false;
}

bool LockManager::isUnlocked(int x, int y) const{
    const Lock* lock = findLock(x, y);
    return lock != nullptr && lock->isUnlocked;
}

bool LockManager::hasLock(int x, int y) const{
    return findLock(x, y) != nullptr;
}

bool LockManager::hasValidUnusedWord(const Lock& lock, const std::unordered_set<std::string>& wordList, const std::unordered_set<std::string>& usedWords) const{
    for(const std::string& word : wordList){

        if(word.empty()){
            continue;
        }

        if(usedWords.find(word) != usedWords.end()){
            continue;
        }

        if(word.front() == lock.requiredFirstLetter &&
           static_cast<int>(word.length()) == lock.requiredLength){
            return true;
        }
    }
    return false;
}

std::string LockManager::describeLockAt(int x, int y) const{
    const Lock* lock = findLock(x, y);

    if(lock == nullptr){
        return "There is no lock here.";
    }

    if(lock->isUnlocked){
        return "This lock is already open.";
    }

    return "Requires a word starting with " + std::string(1, lock->requiredFirstLetter) + " and having length " + std::to_string(lock->requiredLength) + ".";
}

Lock* LockManager::findLock(int x, int y){
    for(Lock& lock : locks_){
        if(lock.x == x && lock.y == y){
            return &lock;
        }
    }
    return nullptr;
}

const Lock* LockManager::findLock(int x, int y) const{
    for(const Lock& lock : locks_){
        if(lock.x == x && lock.y == y){
            return &lock;
        }
    }
    return nullptr;
}