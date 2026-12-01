#ifndef ATTACKITEM_H
#define ATTACKITEM_H
#include <string>
#include "item.h"

class Player;
class AttackItem : public Item {
private:
    int steps;
    int val;
public:
    explicit AttackItem(int val = 10, int steps = 2);
    virtual void usage(Player& t) override;
    virtual std::string getName() const override;
};
#endif