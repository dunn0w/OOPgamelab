#pragma once
#include "session.h"
#include "theme.h"

class GUI {
	Theme theme;
	std::string keys;
	void viewField(fieldIO& field, std::pair<int,int> playerPos, int fov,
				   const std::map<std::pair<int,int>, Entity>& robots, int type);
	void viewInfo(const Player& player);
	void showMsg(int code);
	void showInventory(const Player& player);
public:
	explicit GUI(std::string bindings) : keys(std::move(bindings)) {}
	template<bool Custom>
	void setup() {
		if constexpr (Custom) {
			Theme custom;
			if (custom.load()) theme = std::move(custom);
			else message("Ошибка theme.cfg, используется стандартный вид");
		}
	}
	void message(const std::string& text);
	void feedback(const Session& game);
	void show(Session* game);
};
