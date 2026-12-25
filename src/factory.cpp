#include "factory.h"


#include <utility>
#include "fieldIO.h"
#include "cell.h"
#include <map>
#include <random>

Factory::Factory(std::pair<int, int> position, fieldIO& field, int steps){
    this->position = position;
    this->steps = steps;
    field.factorifyCell(position);
    field.factorifyCell({position.first+1, position.second});
    field.factorifyCell({position.first, position.second+1});
    field.factorifyCell({position.first+1, position.second+1});
}

bool checkIsAvailable(fieldIO& field, std::map<std::pair<int, int>, Entity>& robots, std::pair<int, int> playerPos, std::pair<int, int> position){
    if (position.first < 0 || position.first >= field.getHeight()){
        return false;
    }
    if (position.second < 0 || position.second >= field.getWidth()){
        return false;
    }
    if (position == playerPos){
        return false;
    }
    if (field.isCellStayable(position) == false){
        return false;
    }
    for (auto& entry : robots){
        if (entry.first == position){
            return false;
        }
    }
    return true;
}


void Factory::spawn(fieldIO& field, std::map<std::pair<int, int>, Entity>& robots, std::pair<int, int> playerPos, int step){
    if (step%this->steps != 0){
        return;
    }
    int timings = 0;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1, 8);
    std::map<int, std::pair<int, int>> vars;
    vars[1] = {this->position.first-1, this->position.second};
    vars[2] = {this->position.first-1, this->position.second+1};
    vars[3] = {this->position.first, this->position.second+2};
    vars[4] = {this->position.first+1, this->position.second+2};
    vars[5] = {this->position.first+2, this->position.second+1};
    vars[6] = {this->position.first+2, this->position.second};
    vars[7] = {this->position.first+1, this->position.second-1};
    vars[8] = {this->position.first, this->position.second-1};

    int random_num = distrib(gen);
    while (checkIsAvailable(field, robots, playerPos, vars[random_num]) == false){
        if (timings > 20){
            break;
        }
        timings++;
        random_num = distrib(gen);
    }
    if (timings < 20){
        robots.emplace(vars[random_num], Entity(vars[random_num], 'E'));
    }
    return;
}