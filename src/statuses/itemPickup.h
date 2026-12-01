#ifndef ITEMPICKUP_H
#define ITEMPICKUP_H

#include "status.h"

class ItemPickup : public Status {
    bool granted = false;
public:
    void onTurnStart(Robot& target) override;
    void onTurnEnd(Robot&) override {}
    void absorb(Status&) override {}
    int absorbDamage(int incoming) override { return incoming; }
    bool isExpired() const override { return granted; }
    std::string getName() const override { return "ItemPickup"; }
};

#endif