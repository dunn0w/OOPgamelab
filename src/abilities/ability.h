#ifndef ABILITY_H
#define ABILITY_H
#include <string>
#include <vector>
#include <utility>

class Robot;
class fieldIO;

class Ability {
public:
    virtual ~Ability() = default;
    virtual bool needsTarget() const = 0;
    virtual int use(Robot& user, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) = 0;
    virtual int getEnergyCost() const = 0;
    virtual std::string getName() const = 0;
    virtual int upgrade() = 0;
};
#endif