#ifndef FACTORY_H
#define FACTORY_H


#include <utility>
#include "fieldIO.h"
#include "entity.h"


class Factory {
private:
    std::pair<int, int> position;
    int steps = 5;
    bool checkIsAvailable(fieldIO&, std::map<std::pair<int,int>, Entity>&,
                          std::pair<int,int>, std::pair<int,int>);
public:
    explicit Factory(std::pair<int, int> position, fieldIO& field, int steps=3);
    void spawn(fieldIO& field, std::map<std::pair<int, int>, Entity>& robots, std::pair<int, int> playerPos, int step, int bonus);
    ~Factory() = default;
};


#endif