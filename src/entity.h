#ifndef ENTITY_H
#define ENTITY_H

#include "robot.h"
#include <map>


class Entity: public Robot {
private:
public:
    
    using Robot::Robot;

    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;
    Entity(Entity&&) = default;
    Entity& operator=(Entity&&) = default;

    ~Entity() = default;
};


#endif