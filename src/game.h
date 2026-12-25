#ifndef GAME_H
#define GAME_H

#include "fieldIO.h"
#include "entity.h"
#include "player.h"
#include "factory.h"
#include "gui.h"
#include <map>
#include <vector>


class Game {
private:
    int steps = 0;
    int guiType = 0;
    GUI gui;
    fieldIO field;
    Player player;
    std::map<std::pair<int, int>, Entity> robots;
    std::map<std::pair<int, int>, Factory> factories;
public:
    explicit Game(const std::string& filename);
    int moveRobot(std::pair<int, int> position, char direction);
    std::vector<std::pair<int, int>> getAllPoses();
    std::vector<Robot*> getAllRobots();
    int cleanUpDead(Robot& killa);
    int movePlayer(std::string directions);
    void selector();
    void generateCellStatuses();
    void makeStatusFromRecipe(const CellStatusRecipe& r, Robot& target);
    void applyCellStatusOnStep(std::pair<int,int> pos, Robot& target);

    void gameCycle();
    ~Game() = default;
};


#endif