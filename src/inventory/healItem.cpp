#include "healItem.h"
#include "../player.h"

HealItem::HealItem(int hp){
    this->hp = hp;
}

void HealItem::usage(Player& t){
    t.healSelf(this->hp);
}

std::string HealItem::getName() const {
    return "HealItem";
}