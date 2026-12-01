#ifndef HEALITEM_H
#define HEALITEM_H
#include <string>
#include "item.h"

class Player;
class HealItem : public Item {
private:
    int hp;
public:
    explicit HealItem(int hp = 10);
    virtual void usage(Player& t) override;
    virtual std::string getName() const override;
};
#endif