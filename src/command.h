#pragma once
#include <utility>

struct Command {
	enum Type { North, South, West, East, Ability, Item, View, Wait,
				Save, Load, Menu, NewGame, Quit, Choose, Invalid };
	Type type = Invalid;
	int index = 0;
	std::pair<int,int> target{-1,-1};
};
