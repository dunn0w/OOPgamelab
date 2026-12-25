#pragma once
#include "fieldIO.h"
#include <sstream>
#include <cstdlib>

// Zero means an endless campaign.
template<int Count>
class RandomLevels {
public:
	explicit RandomLevels(const std::vector<std::string>&) {}
	bool finished(int level) const { return Count > 0 && level >= Count; }
	int bonus(int level) const { return level-1; }
	fieldIO create(int level) const {
		std::ostringstream map;
		map << "10 10\n-----\n";
		// Odd rows and columns form a connected network.
		for (int i=0; i<10; ++i) {
			for (int j=0; j<10; ++j) {
				bool wall = i%2==0 && j%2==0 && std::rand()%2;
				map << (wall ? '#' : std::rand()%8 ? '.' : '*');
			}
			map << '\n';
		}
		map << "-----\nP 5 1\n";
		for (int i=0; i<std::min(level+1, 5); ++i)
			map << "E " << 2*i+1 << ' ' << 4+std::rand()%6 << '\n';
		std::istringstream input(map.str());
		return fieldIO(input);
	}
};
