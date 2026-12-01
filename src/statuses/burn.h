#ifndef BURN_H
#define BURN_H
#include "status.h"
class Burn : public Status {
private:
    int turnsLeft;
    int dmg;
public:
    explicit Burn(int turns = 1, int dmg = 5);
    void onTurnStart(Robot& t) override;
    void onTurnEnd(Robot& t) override;
    void absorb(Status& o) override;
    int  absorbDamage(int in) override;
    bool isExpired() const override;
    std::string getName() const override;
};
#endif