#include "burn.h"
#include "../robot.h"

Burn::Burn(int turns, int damage){
    this->turnsLeft = turns;
    this->dmg = damage;
}

void Burn::onTurnStart(Robot& t){
    t.applyDamage(this->dmg);
}

void Burn::onTurnEnd(Robot&){
    this->turnsLeft--;
}

void Burn::absorb(Status& o){
    this->turnsLeft += static_cast<Burn&>(o).turnsLeft;
}

int Burn::absorbDamage(int in){
    return in;
}

bool Burn::isExpired() const {
    return this->turnsLeft <= 0;
}

std::string Burn::getName() const {
    return "Burn";
}