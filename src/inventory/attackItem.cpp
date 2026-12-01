#include "attackItem.h"
#include "../player.h"

AttackItem::AttackItem(int val, int steps){
    this->val = val;
    this->steps = steps;
}

void AttackItem::usage(Player& t){
    t.addTemporaryAttack(this->val, this->steps);
}

std::string AttackItem::getName() const {
    return "AttackItem";
}