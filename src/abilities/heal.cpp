#include "heal.h"
#include "../robot.h"
#include "../statuses/shield.h"
#include <iostream>

Heal::Heal() {
    this->healAmount = 20;
    this->energyCost = 5;
}

int Heal::use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) {
    (void)field; (void)occupiedCells; (void)target; (void)targets;
    user.spendEnergy(this->energyCost);
    int shield = std::max(user.getHP() + this->healAmount - user.getMaxHP(), 0);
    user.healSelf(this->healAmount);
    user.applyStatus(std::make_unique<Shield>(shield));
    return 8;
}

int Heal::getEnergyCost() const {
    return this->energyCost;
}

std::string Heal::getName() const {
    return "Heal";
}

int Heal::upgrade() {
    this->healAmount += 10;
    return 14;
}