#include "slow.h"

Slow::Slow(int turns){
    this->turnsLeft = turns;
}

void Slow::onTurnStart(Robot&){}

void Slow::onTurnEnd(Robot&){
    this->turnsLeft--;
}

void Slow::absorb(Status& o){
    this->turnsLeft += static_cast<Slow&>(o).turnsLeft;
}

int Slow::absorbDamage(int in){
    return in;
}

bool Slow::isExpired() const {
    return this->turnsLeft <= 0;
}

std::string Slow::getName() const {
    return "Slow";
}