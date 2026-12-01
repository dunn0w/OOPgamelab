#include "roundPush.h"
#include "../robot.h"
#include "../statuses/overload.h"
#include <iostream>
#include <algorithm>
#include <utility>

RoundPush::RoundPush() {
    this->energyCost = 10;
    this->radius = 1;
    this->damage = 50;
}

int RoundPush::use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) {
    (void)field; (void)occupiedCells; (void)target;
    std::pair<int, int> c = user.getCoords();
    for (Robot* r : targets) {
        if (r == &user) continue;
        if (r->isEnemy() == user.isEnemy()) continue;

        std::pair<int, int> p = r->getCoords();
        int dRow = std::abs(p.first  - c.first);
        int dCol = std::abs(p.second - c.second);
        if (std::max(dRow, dCol) > this->radius) continue;

        r->push(this->damage);
        r->applyStatus(std::make_unique<Overload>());
    }

    user.spendEnergy(this->energyCost);
    return 11;
}

int RoundPush::getEnergyCost() const {
    return this->energyCost;
}

std::string RoundPush::getName() const {
    return "RoundPush";
}

int RoundPush::upgrade() {
    this->radius++;
    return 16;
}