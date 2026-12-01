#include "game.h"
#include "fieldIO.h"
#include "robot.h"
#include "player.h"
#include "entity.h"
#include "factory.h"
#include "gui.h"
#include "abilities/heal.h"
#include "abilities/teleport.h"
#include "abilities/roundPush.h"
#include "abilities/shoot.h"
#include "statuses/slow.h"
#include "statuses/overload.h"
#include "statuses/burn.h"
#include "statuses/shield.h"
#include "statuses/itemPickup.h"
#include "inventory/healItem.h"
#include "inventory/attackItem.h"
#include "inventory/energyItem.h"
#include <string>
#include <iostream>
#include <vector>
#include <map>
#include <random>

Game::Game(const std::string& filename){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(1, 2);
    this->field = fieldIO(filename);
    std::pair<int, int> playerPos = this->field.findPlayerPos();
    this->player = Player(playerPos, 'T');
    std::vector<std::pair<int, int>> fpos = this->field.findFactoriesPos();
    int random_num = distrib(gen);
    for (const auto& pos : fpos) {
        this->factories.emplace(pos, Factory(pos, this->field));
    }
    std::vector<std::pair<int, int>> enemiesPos = this->field.findEnemiesPos();
    for (const auto& pos : enemiesPos) {
        this->robots.emplace(pos, Entity(pos, 'E'));
        random_num = distrib(gen);
        if (random_num == 1){
            this->robots[pos].addAbility(std::make_unique<Heal>());
        } else {
            this->robots[pos].addAbility(std::make_unique<Teleport>());
        }
    }
    std::vector<std::pair<int, int>> teammatesPos = this->field.findTeammatesPos();
    for (const auto& pos : teammatesPos) {
        this->robots.emplace(pos, Entity(pos, 'T'));
        random_num = distrib(gen);
        if (random_num == 1){
            this->robots[pos].addAbility(std::make_unique<Heal>());
        } else {
            this->robots[pos].addAbility(std::make_unique<Teleport>());
        }
    }

    this->selector();

    this->player.addItem(std::make_unique<HealItem>(10));
    this->player.addItem(std::make_unique<AttackItem>(10, 2));
    this->player.addItem(std::make_unique<EnergyItem>(10));

    this->generateCellStatuses();

    gui.viewField(this->field, this->player.getCoords(), this->player.getFov(), this->robots, this->guiType);
    gui.viewInfo(this->player);
}

std::vector<std::pair<int, int>> Game::getAllPoses(){
    std::vector<std::pair<int, int>> allPoses;
    allPoses.push_back(this->player.getCoords());
    for (auto& pos : this->robots){
        allPoses.push_back(pos.second.getCoords());
    }
    return allPoses;
}

std::vector<Robot*> Game::getAllRobots(){
    std::vector<Robot*> allRobots;
    allRobots.push_back(&this->player);
    for (auto& pos : this->robots){
        allRobots.push_back(&pos.second);
    }
    return allRobots;
}

int Game::cleanUpDead(Robot& killa){
    std::vector<std::pair<int, int>> allPoses = this->getAllPoses();
    int nextUpCnt = 0;
    for (long unsigned int i = 0; i < allPoses.size(); i++){
        if (allPoses[i] != this->player.getCoords()){
            if (robots[allPoses[i]].getHP() == 0){
                nextUpCnt += killa.expUp(2);
                robots.erase(allPoses[i]);
                gui.showMsg(2);
            }
        }
    }
    return nextUpCnt;
}

int Game::moveRobot(std::pair<int, int> position, char direction){
    std::pair<int, int> res = {0, 0};
    std::vector<std::pair<int, int>> allPoses = this->getAllPoses();

    Robot::moveResults results = this->robots.at(position).move(field, direction, allPoses);
    std::pair<int, int> newPos = results.newCoords;


    if (results.entityCoords.first != -1){
        res = this->player.interact(robots.at(results.entityCoords));
        int r = res.first;
        if (this->player.getCoords() != results.entityCoords){
            res = this->robots.at(position).interact(robots.at(results.entityCoords));
            r = res.first;
        } else {
            res = this->robots.at(position).interact(this->player);
            r = res.first;
        }
        if (r == 2){
            robots.erase(results.entityCoords);
        }
        if (r != 0){
            gui.showMsg(r);
        }
    }

    auto nh = robots.extract(position);
    nh.key() = newPos;
    robots.insert(std::move(nh));
    if (results.entityCoords.first == -1 && newPos != position){
        this->applyCellStatusOnStep(newPos, this->robots.at(newPos));
    }
    return res.second;
}


int Game::movePlayer(std::string directions){
    std::pair<int, int> res = {0, 0};
    for (long unsigned int i = 0; i < directions.length(); i++){

        std::pair<int,int> oldPos = this->player.getCoords();
        std::vector<std::pair<int, int>> allPoses = this->getAllPoses();

        Robot::moveResults results = this->player.move(field, directions[i], allPoses);

        if (results.entityCoords.first != -1){
            res = this->player.interact(robots.at(results.entityCoords));
            int r = res.first;
            if (r == 2){
                robots.erase(results.entityCoords);
            }
            if (r != 0){
                gui.showMsg(r);
            }
        } else if (results.newCoords != oldPos){
            this->applyCellStatusOnStep(results.newCoords, this->player);
        }
    }
    return res.second;
}

void Game::selector(){
    int chooseToPwrUp = gui.selectPwrUp();
    bool isAchieved = false;
    std::string abilName;
    switch (chooseToPwrUp)
    {
    case 1:
        for (int i = 0; i < this->player.getAbilityCount(); i++){
            if (this->player.getAbilityName(i) == "Heal"){
                isAchieved = true;
                gui.showMsg(this->player.upgradeAbility(i));
            }
        }
        break;

        case 2:
        for (int i = 0; i < this->player.getAbilityCount(); i++){
            if (this->player.getAbilityName(i) == "Teleport"){
                isAchieved = true;
                gui.showMsg(this->player.upgradeAbility(i));
            }
        }
        break;

        case 3:
        for (int i = 0; i < this->player.getAbilityCount(); i++){
            if (this->player.getAbilityName(i) == "RoundPush"){
                isAchieved = true;
                gui.showMsg(this->player.upgradeAbility(i));
            }
        }
        break;

        case 4:
        for (int i = 0; i < this->player.getAbilityCount(); i++){
            if (this->player.getAbilityName(i) == "Shoot"){
                isAchieved = true;
                gui.showMsg(this->player.upgradeAbility(i));
            }
        }
        break;
    
        default:
            break;
    }

    if (isAchieved == false){
        switch (chooseToPwrUp)
        {
        case 1:
            this->player.addAbility(std::make_unique<Heal>());
            break;

        case 2:
            this->player.addAbility(std::make_unique<Teleport>());
            break;

        case 3:
            this->player.addAbility(std::make_unique<RoundPush>());
            break;

        case 4:
            this->player.addAbility(std::make_unique<Shoot>());
            break;
             
        default:
            break;
        }
        gui.showMsg(18);
    }
}

void Game::generateCellStatuses(){
    for (int i = 0; i < this->field.getHeight(); i++)
      for (int j = 0; j < this->field.getWidth(); j++){
        std::pair<int,int> p{i, j};
        if (!this->field.isCellStayable(p)) continue;
        int roll = std::rand() % 100;
        int cnt = (roll < 70) ? 0 : (roll < 95) ? 1 : 2;
        for (int c = 0; c < cnt; c++){
            CellStatusRecipe r;
            r.type = (CellStatusType)(std::rand() % 5);
            r.value = 10 + std::rand() % 15;
            r.duration = 1 + std::rand() % 3;
            this->field.addCellStatus(p, r);
        }
      }
}

void Game::makeStatusFromRecipe(const CellStatusRecipe& r, Robot& target){
    switch (r.type){
        case CS_SLOW: target.applyStatus(std::make_unique<Slow>(r.duration)); break;
        case CS_OVERLOAD: target.applyStatus(std::make_unique<Overload>()); break;
        case CS_BURN: target.applyStatus(std::make_unique<Burn>(r.value, r.duration)); break;
        case CS_SHIELD: target.applyStatus(std::make_unique<Shield>(r.value)); break;
        case CS_ITEM: target.applyStatus(std::make_unique<ItemPickup>()); break;
    }
}

void Game::applyCellStatusOnStep(std::pair<int,int> pos, Robot& target){
    CellStatusRecipe r;
    if (this->field.popRandomCellStatus(pos, r))
        this->makeStatusFromRecipe(r, target);
}


void Game::gameCycle(){
    std::string input = gui.input();
    while (input != "q"){
        while (input == "m") {
            gui.showMsg(22);
            this->guiType = (this->guiType+1)%4;
            gui.viewField(this->field, this->player.getCoords(), this->player.getFov(), this->robots, this->guiType);
            gui.viewInfo(this->player);
            input = gui.input();
        }
        while (input == "i") {
            gui.showInventory(this->player);
            int idx = gui.getItemIndex(this->player);
            this->player.applyItem(idx);
            input = gui.input();
        }
        int nuc = 0;
        this->player.turnStart();
        while (input == "a") {
            std::vector<Robot*> robs = this->getAllRobots();
            int idx = gui.getAbility(this->player);
            std::pair<int, int> target = {-1, -1};
            if (this->player.abilityNeedsTarget(idx)) {
                target = gui.getCoords();
            }
            if (!this->player.canUseAbility()) {
                this->player.removeStatus("Overload");
                gui.showMsg(20);
                while (input == "a") {
                    gui.showMsg(21);
                    input = gui.input();
                }
                break;
            } else {
                gui.showMsg(this->player.useAbility(idx, this->field, this->getAllPoses(), target, robs));
            }
            input = gui.input();
        }
        if (input == "q"){
            break;
        }
        if (!this->player.canMove()) {
            gui.showMsg(19);
        } else {
            nuc += this->movePlayer(input);
        }
        
        nuc += this->cleanUpDead(this->player);
        if (nuc > 0){
            this->selector();
        }
        this->player.turnEnd();
        this->steps++;
        gui.viewField(this->field, this->player.getCoords(), this->player.getFov(), this->robots, this->guiType);

        for (auto& [pos, robot] : this->robots){ 
            robot.turnStart();
            if (robot.canMove()) this->moveRobot(pos, 'W');
            robot.turnEnd();
            gui.viewField(this->field, this->player.getCoords(), this->player.getFov(), this->robots, this->guiType);
        }

        for (auto& [pos, factory] : this->factories){
            factory.spawn(this->field, this->robots, this->player.getCoords(), this->steps);
            gui.viewField(this->field, this->player.getCoords(), this->player.getFov(), this->robots, this->guiType);
        }

        if (!player.isAlive()){
            gui.showMsg(5);
            return;
        }

        this->player.restoreEnergy();
        for (auto& [pos, robot] : this->robots){
            robot.restoreEnergy();
        }
        gui.viewInfo(this->player);
        
        input = gui.input();
    }
}