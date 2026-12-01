#ifndef ITEM_H
#define ITEM_H
#include <string>
class Player;
class Item {
public:
    virtual ~Item() = default;
    virtual void usage(Player& t) = 0;
    virtual std::string getName() const = 0;
};
#endif