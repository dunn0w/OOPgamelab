#pragma once
#include "fieldIO.h"
#include <sstream>

class FixedLevels {
	std::vector<std::string> maps;
public:
	explicit FixedLevels(const std::vector<std::string>& files) : maps(files) {
		for (const auto& map : maps) {
			std::istringstream input(map);
			fieldIO check(input);
		}
	}
	bool finished(int level) const { return level >= int(maps.size()); }
	fieldIO create(int level) const {
		std::istringstream input(maps.at(level-1));
		return fieldIO(input);
	}
	int bonus(int) const { return 0; }
};
