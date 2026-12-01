#include "player.h"

bool Player::isAlive(){
    return this->getHP() != 0;
}

void Player::addItem(std::unique_ptr<Item> item) {
    items.push_back(std::move(item));
}

void Player::applyItem(int index) {
    if (index < 0 || index >= (int)items.size()) return;
    items[index]->usage(*this);
    items.erase(items.begin() + index);
}

int Player::getItemsCount() const {
    return (int)items.size();
}

std::string Player::getItemName(int index) const {
    if (index < 0 || index >= (int)items.size()) return "";
    return items[index]->getName();
}