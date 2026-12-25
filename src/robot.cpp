#include "robot.h"
#include "fieldIO.h"
#include <iostream>
#include <utility>
#include <algorithm>
#include <vector>

Robot::Robot(std::pair<int, int> position, char enemy){
    this->position = position;
    this->enemy = enemy=='E';
};

bool Robot::isEnemy() const{
    return this->enemy;
}


Robot::moveResults Robot::move(fieldIO& field, char direction, std::vector<std::pair<int, int>> allPoses){
    

    moveResults results = {this->position, std::pair<int, int>{-1, -1}};
    if (this->canMove() == false){
        return results;
    }
    if (this->getEnergy() < 1){
        return results;
    }
    std::pair<int, int> destination = this->position;

    switch (direction) {
        case 'N':
            destination.first = std::max(0, destination.first - 1);
            break;

        case 'S':
            destination.first = std::min(field.getHeight() - 1, destination.first + 1);
            break;

        case 'W':
            destination.second = std::max(0, destination.second - 1);
            break;

        case 'E':
            destination.second = std::min(field.getWidth() - 1, destination.second + 1);
            break;
    }

    for (long unsigned int i = 0; i < allPoses.size(); i++){
        if (destination == allPoses[i] && allPoses[i]!=this->position){
            results.entityCoords = allPoses[i];
            return results;
        }
    }
    
    if (results.entityCoords.first == -1){
        if (this->position == destination){
            return results;
        }
        if (field.getCell(destination) == '.') {
            if (this->getEnergy() < 1){
                return results;
            }
            this->spendEnergy(1);
            this->position = destination;
        }
        if (field.getCell(destination) == '*') {
            if (this->getEnergy() < 2){
                return results;
            }
            this->spendEnergy(2);
            this->position = destination;
        }
    }

    results.newCoords = this->position;
    return results;
}

int Robot::heal(int attack){
    this->health = std::min(this->maxHealth, this->health+(attack/2));
    int r = 3;
    if (this->health == this->maxHealth){
        r = 4;
    }
    return r;
}

void Robot::healSelf(int amount) {
    this->health = std::min(this->maxHealth, this->health + amount);
}

int Robot::push(int attack) {
    applyDamage(attack);
    return this->health == 0 ? 2 : 1;
}

int Robot::expUp(int val){
    this->exp += val;
    if (this->exp >= this->expToLvlUp){
        this->exp = 0;
        this->attack += 10;
        this->maxEnergy += 5;
        this->health = maxHealth;
        this->maxHealth += 10;
        return 1;
    }
    return 0;
}

std::pair<int, int> Robot::interact(Robot& entity){
    int r, eu = 0;
    if (entity.enemy == this->enemy){
        if (this->energy < 2) {
            return {0, 0};
        }
        r = entity.heal(this->getEffectiveAttack());
        this->spendEnergy(2);
    } else {
        if (this->energy < 3) {
            return {0, 0};
        }
        r = entity.push(this->getEffectiveAttack());
        this->spendEnergy(3);
    }
    if (r == 2){
        eu = this->expUp(2);
    }
    if (r == 4){
        eu = this->expUp(1);
    }
    return {r, eu};
}

std::pair<int, int> Robot::getCoords() const{
    return this->position;
}

int Robot::getHP() const{
    return this->health;
}

int Robot::getMaxHP() const{
    return this->maxHealth;
}

int Robot::getEXP() const{
    return this->exp;
}

int Robot::getEXPtoLvlUp() const{
    return this->expToLvlUp;
}

int Robot::getAttack() const{
    return this->getEffectiveAttack();
}

int Robot::getFov() const{
    return this->fov;
}

void Robot::restoreEnergy(){
    this->energy = this->maxEnergy;
}

int Robot::getEnergy() const{
    return this->energy;
}

void Robot::spendEnergy(int val){
    this->energy -= val;
}

void Robot::teleport(std::pair<int, int> target){
    this->position = target;
}

void Robot::addTemporaryAttack(int value, int turns){
    this->attackBoost = value;
    this->attackBoostTurns = turns;
}

void Robot::processAttackBoost(){
    if (this->attackBoostTurns > 0) {
        this->attackBoostTurns--;
        if (this->attackBoostTurns == 0) {
            this->attackBoost = 0;
        }
    }
}

int Robot::getEffectiveAttack() const{
    return this->attack + this->attackBoost;
}

void Robot::energyBoost(int val){
    this->energy += val;
}

void Robot::addAbility(std::unique_ptr<Ability> ability) {
    this->abilities.push_back(std::move(ability));
}

int Robot::useAbility(int index, fieldIO& field, const std::vector<std::pair<int, int>>& occupiedCells, std::pair<int, int> target, const std::vector<Robot*>& targets) {
    if (index < 0 || index >= (int)this->abilities.size()) return 6;
    Ability& ability = *this->abilities[index];
    if (this->energy < ability.getEnergyCost()) return 7;
    return ability.use(*this, field, occupiedCells, target, targets);
}

bool Robot::abilityNeedsTarget(int index) const {
    if (index < 0 || index >= (int)this->abilities.size()) return false;
    return this->abilities[index]->needsTarget();
}

int Robot::getAbilityCount() const {
    return (int)this->abilities.size();
}

std::string Robot::getAbilityName(int index) const {
    if (index < 0 || index >= (int)this->abilities.size()) return "";
    return this->abilities[index]->getName();
}

int Robot::upgradeAbility(int idx){
    return this->abilities[idx]->upgrade();
}



void Robot::applyStatus(std::unique_ptr<Status> s) {
    for (auto& e : statuses)
        if (e->getName() == s->getName()) { e->absorb(*s); return; }
    statuses.push_back(std::move(s));
}
void Robot::turnStart() {
    for (auto& s : statuses) s->onTurnStart(*this);
    for (auto it = statuses.begin(); it != statuses.end(); )
        if ((*it)->isExpired()) it = statuses.erase(it); else ++it;
}
void Robot::turnEnd() {
    for (auto& s : statuses) s->onTurnEnd(*this);
    for (auto it = statuses.begin(); it != statuses.end(); )
        if ((*it)->isExpired()) it = statuses.erase(it); else ++it;
    this->processAttackBoost();
}
bool Robot::canMove() const {
    for (auto& s : statuses) if (s->getName() == "Slow") return false;
    return true;
}
bool Robot::canUseAbility() const {
    for (auto& s : statuses) if (s->getName() == "Overload") return false;
    return true;
}
void Robot::removeStatus(const std::string& name) {
    for (auto it = statuses.begin(); it != statuses.end(); )
        if ((*it)->getName() == name) it = statuses.erase(it); else ++it;
}
void Robot::applyDamage(int raw) {
    int rem = raw;
    for (auto& s : statuses) rem = s->absorbDamage(rem);
    this->health = std::max(0, this->health - rem);
}

int Robot::getStatusCount() const {
    return (int)this->statuses.size();
}

std::string Robot::getStatusName(int index) const {
    if (index < 0 || index >= (int)this->statuses.size()) return "";
    return this->statuses[index]->getName();
}