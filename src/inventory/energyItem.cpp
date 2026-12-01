#include "energyItem.h"
#include "../player.h"

EnergyItem::EnergyItem(int val){
    this->val = val;
}

void EnergyItem::usage(Player& t){
    t.energyBoost(this->val);
}

std::string EnergyItem::getName() const {
    return "EnergyItem";
}