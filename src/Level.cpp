#include"Level.hpp"

bool Level::isValid() const{

    if(static_cast<int>(rows.size()) != height){
        return false;
    }

    for(const std::string& row : rows){
        if(static_cast<int>(row.size()) != width){
            return false;
        }
    }

    return true;
}