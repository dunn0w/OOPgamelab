#ifndef GUI_H
#define GUI_H

#include "player.h"
#include "entity.h"


class GUI {
private:
public:
    explicit GUI() = default;
    void viewField(fieldIO& field, std::pair<int, int> playerPos, int fov, const std::map<std::pair<int, int>, Entity>& robots, int type = 0);
    void viewInfo(const Player& player); 
    void showMsg(int code);
    std::string input();
    std::pair<int, int> getCoords();
    int getAbility(const Player& player);
    int selectPwrUp();
    void showInventory(const Player& player);
    int getItemIndex(const Player& player);
    ~GUI() = default;
};


#endif