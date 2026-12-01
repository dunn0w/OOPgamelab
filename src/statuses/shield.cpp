#include "shield.h"
#include <algorithm>

Shield::Shield(int amount){
    this->amount = amount;
}

void Shield::onTurnStart(Robot&){}

void Shield::onTurnEnd(Robot&){}

void Shield::absorb(Status& o){
    this->amount += static_cast<Shield&>(o).amount;
}

int Shield::absorbDamage(int in){
    int taken = std::min(in, this->amount);
    this->amount -= taken;
    return in - taken;
}

bool Shield::isExpired() const {
    return this->amount <= 0;
}

std::string Shield::getName() const {
    return "Shield";
}