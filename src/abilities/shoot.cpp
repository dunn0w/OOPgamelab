#include "shoot.h"
#include "../robot.h"
#include "../statuses/burn.h"
#include <iostream>
#include <algorithm>
#include <utility>

Shoot::Shoot() {
    this->energyCost = 10;
    this->radius = 3;
    this->damage = 15;
}

int Shoot::use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) {
    (void)occupiedCells;
    if (target.first < 0 || target.first >= field.getHeight()) return 12;
    if (target.second < 0 || target.second >= field.getWidth()) return 12;

    if (target == user.getCoords()) return 12;

    int dRow = std::abs(target.first - user.getCoords().first);
    int dCol = std::abs(target.second - user.getCoords().second);
    if (std::max(dRow, dCol) > this->radius) return 12;

    if (!field.isCellStayable(target)) return 12;

    for (const auto& pos : targets) {
        if (pos->getCoords() == target){
            if (pos->isEnemy() == user.isEnemy()){
                return 12;
            }
            user.spendEnergy(this->energyCost);
            pos->push(damage);
            pos->applyStatus(std::make_unique<Burn>(5, 2));
            return 13;
        }
    }

    
    return 12;
}

int Shoot::getEnergyCost() const {
    return this->energyCost;
}

std::string Shoot::getName() const {
    return "Shoot";
}

int Shoot::upgrade() {
    this->damage += 2;
    return 17;
}