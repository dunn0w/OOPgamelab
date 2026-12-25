#pragma once
#include "session.h"
#include <cstdlib>

template<class Levels>
class Game final : public Session {
	Levels levels;
	void nextLevel() {
		auto map = levels.create(level);
		start(std::move(map), levels.bonus(level));
	}
public:
	Game(unsigned seed, int difficulty, const std::vector<std::string>& maps)
		: Session(seed, difficulty), levels(maps) {
		nextLevel();
	}

	// One iteration per command, shared by live play and save replay.
	bool apply(const Command& command) override {
		if (result != Playing) return false;
		auto before = random;
		std::srand(random());
		if (!action(command)) { random = before; return false; }
		if (!player.isAlive()) result = Lost;
		else if (!choosing() && cleared()) {
			if (levels.finished(level)) result = Won;
			else {
				++level;
				nextLevel();
			}
		}
		return true;
	}
};
