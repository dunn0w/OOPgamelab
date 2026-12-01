#ifndef ENERGYITEM_H
#define ENERGYITEM_H
#include <string>
#include "item.h"

class Player;
class EnergyItem : public Item {
private:
    int val;
public:
    explicit EnergyItem(int val = 10);
    virtual void usage(Player& t) override;
    virtual std::string getName() const override;
};
#endif