#ifndef PLAYER_H
#define PLAYER_H

#include "robot.h"
#include "inventory/healItem.h"


class Player: public Robot {
private:
    std::vector<std::unique_ptr<Item>> items;
public:
    using Robot::Robot;

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    Player(Player&&) = default;
    Player& operator=(Player&&) = default;

    void addItem(std::unique_ptr<Item> item);
    void applyItem(int index);
    int getItemsCount() const;
    std::string getItemName(int index) const;
    
    bool isAlive();
    ~Player() = default;
};


#endif