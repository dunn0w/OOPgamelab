#ifndef HEAL_H
#define HEAL_H

#include "ability.h"
#include <string>

class Heal : public Ability {
private:
    int healAmount;
    int energyCost;

public:
    Heal();
    bool needsTarget() const override { return false; }
    int use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) override;
    int getEnergyCost() const override;
    std::string getName() const override;
    int upgrade() override;
};

#endif