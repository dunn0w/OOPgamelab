#ifndef SLOW_H
#define SLOW_H
#include "status.h"
class Slow : public Status {
private: int turnsLeft;
public:
    explicit Slow(int turns = 1);
    void onTurnStart(Robot& t) override;
    void onTurnEnd(Robot& t) override;
    void absorb(Status& o) override;
    int  absorbDamage(int in) override;
    bool isExpired() const override;
    std::string getName() const override;
};
#endif