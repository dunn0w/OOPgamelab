#pragma once
#include <fstream>
#include <map>
#include <string>

class Theme {
	std::map<std::pair<int,char>, std::string> styles;
public:
	bool load() {
		std::ifstream file("theme.cfg");
		if (!file) return false;
		int mode, color;
		char entity, glyph;
		while (!(file >> std::ws).eof()) {
			if (!(file >> mode >> entity >> glyph >> color) || mode<0 || mode>3 ||
				std::string("PETF#.*!").find(entity)==std::string::npos ||
				(color!=0 && (color<30 || color>37))) return false;
			if (!styles.emplace(std::make_pair(mode,entity), color ?
				"\033["+std::to_string(color)+"m"+glyph+"\033[0m" : std::string(1,glyph)).second)
				return false;
		}
		return !styles.empty();
	}
	std::string draw(int mode, char symbol, bool status) const {
		auto it = styles.find({mode, status ? '!' : symbol});
		if (it!=styles.end()) return it->second;
		if ((mode==1 && symbol=='E') || (mode==2 && (symbol=='#'||symbol=='F')) || status)
			return std::string("\033[1;31m")+symbol+"\033[0m";
		return std::string(1,symbol);
	}
};
