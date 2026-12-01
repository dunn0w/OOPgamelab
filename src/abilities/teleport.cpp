#include "teleport.h"
#include "../robot.h"
#include <iostream>
#include <algorithm>
#include <utility>

Teleport::Teleport() {
    this->energyCost = 10;
    this->radius = 5;
}

int Teleport::use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) {
    (void)targets;
    if (target.first < 0 || target.first >= field.getHeight()) return 9;
    if (target.second < 0 || target.second >= field.getWidth()) return 9;

    if (target == user.getCoords()) return 9;

    int dRow = std::abs(target.first - user.getCoords().first);
    int dCol = std::abs(target.second - user.getCoords().second);
    if (std::max(dRow, dCol) > this->radius) return 9;

    if (!field.isCellStayable(target)) return 9;

    for (const auto& pos : occupiedCells) {
        if (pos == target) return 9;
    }

    user.spendEnergy(this->energyCost);
    user.teleport(target);
    return 10;
}

int Teleport::getEnergyCost() const {
    return this->energyCost;
}

std::string Teleport::getName() const {
    return "Teleport";
}

int Teleport::upgrade() {
    this->energyCost -= 2;
    return 15;
}