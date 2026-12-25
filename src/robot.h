#ifndef ROBOT_H
#define ROBOT_H

#include <utility>
#include <memory>
#include "fieldIO.h"
#include "abilities/ability.h"
#include "statuses/status.h"


class Robot {
private:
    int health = 80;
    int maxHealth = 100;
    bool enemy = false;
    int attack = 30;
    std::pair<int, int> position;
    int exp = 8;
    int expToLvlUp = 10;
    int energy = 10;
    int maxEnergy = 10;
    int fov = 30;
    int attackBoost = 0;
    int attackBoostTurns = 0;
    std::vector<std::unique_ptr<Ability>> abilities;
    std::vector<std::unique_ptr<Status>> statuses;
public:
    struct moveResults {
        std::pair<int, int> newCoords;
        std::pair<int, int> entityCoords;
    };
    Robot() = default;

    Robot(const Robot&) = delete;
    Robot& operator=(const Robot&) = delete;

    Robot(Robot&&) = default;
    Robot& operator=(Robot&&) = default;

    explicit Robot(std::pair<int, int> position, char enemy);
    moveResults move(fieldIO& field, char direction, std::vector<std::pair<int, int>> allPoses);
    int heal(int attack);
    void healSelf(int amount);
    int push(int attack);
    int expUp(int val);
    bool isEnemy() const;
    std::pair<int, int> interact(Robot& entity);
    std::pair<int, int> getCoords() const;
    int getHP() const;
    int getMaxHP() const;
    int getEXP() const;
    int getEXPtoLvlUp() const;
    int getAttack() const;
    int getFov() const;
    void restoreEnergy();
    int rank() const { return 1 + (maxHealth - 100) / 10; }
    void raiseRank(int count) {
        while (count-- > 0) expUp(expToLvlUp);
        restoreEnergy();
    }
    void startLevel(std::pair<int,int> pos, bool keepStatuses){
        position = pos;
        restoreEnergy();
        if (!keepStatuses) {
            statuses.clear();
            attackBoost = attackBoostTurns = 0;
        }
    }
    int getEnergy() const;
    void spendEnergy(int val);
    void teleport(std::pair<int, int> target);
    void addTemporaryAttack(int value, int turns);
    void processAttackBoost();
    int getEffectiveAttack() const;
    void energyBoost(int val);

    void addAbility(std::unique_ptr<Ability> ability);
    int useAbility(int index, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets);
    bool abilityNeedsTarget(int index) const;
    int getAbilityCount() const;
    int upgradeAbility(int idx);
    std::string getAbilityName(int index) const;

    void applyStatus(std::unique_ptr<Status> s);
    void turnStart();
    void turnEnd();
    bool canMove() const;
    bool canUseAbility() const;
    void removeStatus(const std::string& name);
    void applyDamage(int raw);
    int getStatusCount() const;
    std::string getStatusName(int index) const;
    virtual ~Robot() = default;
};


#endif