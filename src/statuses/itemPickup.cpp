#include "itemPickup.h"
#include "../robot.h"
#include "../player.h"
#include "../inventory/attackItem.h"
#include "../inventory/energyItem.h"
#include "../inventory/healItem.h"
#include <cstdlib>

void ItemPickup::onTurnStart(Robot& target) {
    Player* player = dynamic_cast<Player*>(&target);
    if (!player) return;

    int roll = std::rand() % 3;

    if (roll == 0) {
        player->addItem(std::make_unique<HealItem>(10));
    } else if (roll == 1) {
        player->addItem(std::make_unique<EnergyItem>(10));
    } else {
        player->addItem(std::make_unique<AttackItem>(10, 2));
    }

    granted = true;
}