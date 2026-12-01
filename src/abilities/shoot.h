#ifndef SHOOT_H
#define SHOOT_H

#include "ability.h"
#include <string>

class Shoot : public Ability {
private:
    int energyCost;
    int radius;
    int damage;
public:
    Shoot();
    bool needsTarget() const override { return true; }
    int use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) override;
    int getEnergyCost() const override;
    std::string getName() const override;
    int upgrade() override;
};

#endif