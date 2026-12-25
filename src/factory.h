#ifndef FACTORY_H
#define FACTORY_H


#include <utility>
#include "fieldIO.h"
#include "entity.h"


class Factory {
private:
    std::pair<int, int> position;
    int steps = 5;
public:
    explicit Factory(std::pair<int, int> position, fieldIO& field, int steps=3);
    void spawn(fieldIO& field, std::map<std::pair<int, int>, Entity>& robots, std::pair<int, int> playerPos, int step);
    ~Factory() = default;
};


#endif