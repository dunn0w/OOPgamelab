#include "session.h"
#include "fieldIO.h"
#include "robot.h"
#include "player.h"
#include "entity.h"
#include "factory.h"
#include <algorithm>
#include "abilities/heal.h"
#include "abilities/teleport.h"
#include "abilities/roundPush.h"
#include "abilities/shoot.h"
#include "statuses/slow.h"
#include "statuses/overload.h"
#include "statuses/burn.h"
#include "statuses/shield.h"
#include "statuses/itemPickup.h"
#include "inventory/healItem.h"
#include "inventory/attackItem.h"
#include "inventory/energyItem.h"
#include <stdexcept>

#include <vector>
#include <map>
#include <random>

Session::Session(unsigned seed, int difficulty) : random(seed), strength(difficulty) {
	if (difficulty < 0 || difficulty > 2) throw std::invalid_argument("Неверная сложность");
	std::srand(random());
	while (difficulty > 0) {
		int flag = 1 << (std::rand()%4);
		if (!(modifiers & flag)) {
			modifiers |= flag;
			--difficulty;
		}
	}
	player.addItem(std::make_unique<HealItem>(10));
	player.addItem(std::make_unique<AttackItem>(10, 2));
	player.addItem(std::make_unique<EnergyItem>(10));
}

void Session::start(fieldIO map, int bonus) {
	field = std::move(map);
	extra = bonus;
	steps = 0;
	robots.clear();
	factories.clear();
	player.startLevel(field.findPlayerPos(), modifiers & Keep);
	for (auto pos : field.findFactoriesPos())
		factories.emplace(pos, Factory(pos, field));
	for (auto pos : field.findEnemiesPos())
		robots.emplace(pos, Entity(pos, 'E'));
	for (auto pos : field.findTeammatesPos())
		robots.emplace(pos, Entity(pos, 'T'));
	for (auto& [pos, robot] : robots) {
		if (robot.isEnemy()) robot.raiseRank(strength + extra);
		if (std::rand()%2) robot.addAbility(std::make_unique<Heal>());
		else robot.addAbility(std::make_unique<Teleport>());
	}
	generateCellStatuses();
	beginTurn();
}

std::vector<std::pair<int, int>> Session::getAllPoses(){
	std::vector<std::pair<int, int>> allPoses;
	allPoses.push_back(this->player.getCoords());
	for (auto& pos : this->robots){
		allPoses.push_back(pos.second.getCoords());
	}
	return allPoses;
}

std::vector<Robot*> Session::getAllRobots(){
	std::vector<Robot*> allRobots;
	allRobots.push_back(&this->player);
	for (auto& pos : this->robots){
		allRobots.push_back(&pos.second);
	}
	return allRobots;
}

int Session::cleanUpDead(Robot& killer) {
	int ranks = 0;
	for (auto it=robots.begin(); it!=robots.end();) {
		if (it->second.getHP() == 0) {
			ranks += killer.expUp(2);
			it = robots.erase(it);
		} else ++it;
	}
	return ranks;
}

void Session::moveRobot(std::pair<int,int> position, char direction) {
	auto& robot = robots.at(position);
	auto move = robot.move(field, direction, getAllPoses());
	auto target = move.entityCoords;
	if (target == player.getCoords()) robot.interact(player);
	else if (target.first != -1) {
		if (robot.interact(robots.at(target)).first == 2) robots.erase(target);
	} else if (move.newCoords != position) {
		auto node = robots.extract(position);
		node.key() = move.newCoords;
		robots.insert(std::move(node));
		applyCellStatusOnStep(move.newCoords, robot);
	}
}

bool Session::selector(int choice) {
	std::unique_ptr<Ability> ability;
	switch (choice) {
		case 1: ability = std::make_unique<Heal>(); break;
		case 2: ability = std::make_unique<Teleport>(); break;
		case 3: ability = std::make_unique<RoundPush>(); break;
		case 4: ability = std::make_unique<Shoot>(); break;
		default: return false;
	}
	for (int i=0; i<player.getAbilityCount(); ++i) {
		if (player.getAbilityName(i) == ability->getName()) {
			if (modifiers & NoUpgrade) return false;
			notice = player.upgradeAbility(i);
			return true;
		}
	}
	player.addAbility(std::move(ability));
	notice = 18;
	return true;
}

void Session::generateCellStatuses(){
	for (int i = 0; i < this->field.getHeight(); i++)
	  for (int j = 0; j < this->field.getWidth(); j++){
		std::pair<int,int> p{i, j};
		if (!this->field.isCellStayable(p)) continue;
		int roll = std::rand() % 100;
		int cnt = (roll < std::max(5, 70-5*extra)) ? 0 : (roll < 95) ? 1 : 2;
		for (int c = 0; c < cnt; c++){
			CellStatusRecipe r;
			r.type = (CellStatusType)(std::rand() % 5);
			r.value = 10 + std::rand() % 15;
			r.duration = 1 + std::rand() % 3;
			this->field.addCellStatus(p, r);
		}
	  }
}

void Session::makeStatusFromRecipe(const CellStatusRecipe& r, Robot& target){
	switch (r.type){
		case CS_SLOW: target.applyStatus(std::make_unique<Slow>(r.duration)); break;
		case CS_OVERLOAD: target.applyStatus(std::make_unique<Overload>()); break;
		case CS_BURN: target.applyStatus(std::make_unique<Burn>(r.duration, r.value)); break;
		case CS_SHIELD: target.applyStatus(std::make_unique<Shield>(r.value)); break;
		case CS_ITEM: target.applyStatus(std::make_unique<ItemPickup>()); break;
	}
}

void Session::applyCellStatusOnStep(std::pair<int,int> pos, Robot& target){
	CellStatusRecipe r;
	if (this->field.popRandomCellStatus(pos, r))
		this->makeStatusFromRecipe(r, target);
}


bool Session::cleared() const {
	return std::none_of(robots.begin(), robots.end(),
		[](const auto& entry){ return entry.second.isEnemy(); });
}

void Session::beginTurn() {
	used = false;
	if (modifiers & RandomStatus)
		makeStatusFromRecipe({CellStatusType(std::rand()%5), 10, 2}, player);
	player.turnStart();
}

void Session::endTurn(char direction) {
	auto old = player.getCoords();
	auto move = player.move(field, direction, getAllPoses());
	if (!player.canMove()) notice = 19;
	if (move.entityCoords.first != -1) {
		auto hit = player.interact(robots.at(move.entityCoords));
		notice = hit.first;
		choices += hit.second;
		if (notice == 2) robots.erase(move.entityCoords);
	}
	player.turnEnd();
	if (move.newCoords != old) applyCellStatusOnStep(move.newCoords, player);
	++steps;
	if (cleared()) return;

	// Snapshot the keys because movement reindexes the map.
	for (auto pos : getAllPoses()) {
		auto it = robots.find(pos);
		if (it == robots.end()) continue;
		auto& robot = it->second;
		robot.turnStart();
		if (!robot.getHP()) {
			robots.erase(it);
			choices += player.expUp(2);
			continue;
		}
		if (robot.canMove()) moveRobot(pos, 'W');
		robot.turnEnd();
		robot.restoreEnergy();
		if (!player.isAlive()) return;
	}
	if (cleared()) return;
	for (auto& [pos, factory] : factories)
		factory.spawn(field, robots, player.getCoords(), steps, strength+extra);
	player.restoreEnergy();
	beginTurn();
}

bool Session::action(const Command& command) {
	notice = 0;
	if (choosing()) {
		if (command.type != Command::Choose || !selector(command.index)) return false;
		--choices;
	} else if (command.type == Command::View) guiType = (guiType+1)%4;
	else if (command.type == Command::Item) {
		if (command.index < 1 || command.index > player.getItemsCount()) return false;
		player.applyItem(command.index-1);
	} else if (command.type == Command::Ability) {
		if (command.index < 1 || command.index > player.getAbilityCount()) return false;
		if (used && (modifiers & Single)) notice = 20;
		else if (!player.canUseAbility()) {
			player.removeStatus("Overload");
			notice = 20;
		} else {
			notice = player.useAbility(command.index-1, field, getAllPoses(),
									   command.target, getAllRobots());
			if (notice == 8 || notice == 10 || notice == 11 || notice == 13) used = true;
			if (notice == 10) applyCellStatusOnStep(command.target, player);
			choices += cleanUpDead(player);
		}
	} else if (command.type == Command::Wait) endTurn(' ');
	else if (command.type >= Command::North && command.type <= Command::East) endTurn("NSWE"[command.type]);
	else return false;
	if ((modifiers & NoUpgrade) && player.getAbilityCount()==4) choices = 0;
	return true;
}
