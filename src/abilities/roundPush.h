#ifndef ROUNDPUSH_H
#define ROUNDPUSH_H

#include "ability.h"
#include <string>

class RoundPush : public Ability {
private:
    int energyCost;
    int radius;
    int damage;
public:
    RoundPush();
    bool needsTarget() const override { return false; }
    int use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) override;
    int getEnergyCost() const override;
    std::string getName() const override;
    int upgrade() override;
};

#endif