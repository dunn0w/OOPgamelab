#ifndef SHIELD_H
#define SHIELD_H
#include "status.h"

class Shield : public Status {
private: int amount;
public:
    explicit Shield(int amount = 1);
    void onTurnStart(Robot& t) override;
    void onTurnEnd(Robot& t) override;
    void absorb(Status& o) override;
    int  absorbDamage(int in) override;
    bool isExpired() const override;
    std::string getName() const override;
};
#endif