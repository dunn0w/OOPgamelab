#ifndef STATUS_H
#define STATUS_H
#include <string>
class Robot;
class Status {
public:
    virtual ~Status() = default;
    virtual void onTurnStart(Robot& target) = 0;
    virtual void onTurnEnd(Robot& target) = 0;
    virtual void absorb(Status& other) = 0;
    virtual int absorbDamage(int incoming) = 0;
    virtual bool isExpired() const = 0;
    virtual std::string getName() const = 0;
};
#endif