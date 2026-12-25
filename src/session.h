#pragma once
#include "command.h"
#include "factory.h"
#include "player.h"
#include <random>

class Session {
public:
	enum Modifier { Single=1, RandomStatus=2, Keep=4, NoUpgrade=8 };
	enum State { Playing, Won, Lost };
	virtual ~Session() = default;
	virtual bool apply(const Command& command) = 0;
	const Player& hero() const { return player; }
	const auto& units() const { return robots; }
	fieldIO& board() { return field; }
	int mode() const { return guiType; }
	int number() const { return level; }
	int rules() const { return modifiers; }
	bool choosing() const { return choices > 0; }
	State state() const { return result; }
	int message() const { return notice; }
protected:
	explicit Session(unsigned seed, int difficulty);
	void start(fieldIO map, int bonus);
	bool action(const Command& command);
	bool cleared() const;
	int level = 1;
	State result = Playing;
	Player player;
	std::mt19937 random;
private:
	int steps = 0, guiType = 0, choices = 1, notice = 0;
	int modifiers = 0, strength, extra = 0;
	bool used = false;
	fieldIO field;
	std::map<std::pair<int,int>, Entity> robots;
	std::map<std::pair<int,int>, Factory> factories;
	std::vector<std::pair<int,int>> getAllPoses();
	std::vector<Robot*> getAllRobots();
	int cleanUpDead(Robot& killer);
	void moveRobot(std::pair<int,int> position, char direction);
	void endTurn(char direction);
	void beginTurn();
	bool selector(int choice);
	void generateCellStatuses();
	void makeStatusFromRecipe(const CellStatusRecipe& r, Robot& target);
	void applyCellStatusOnStep(std::pair<int,int> pos, Robot& target);
};
