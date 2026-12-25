#pragma once
#include "command.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>

class Input {
	std::string keys = "NSWEaim.slqnx";
	const std::vector<std::string> names = {
		"north","south","west","east","ability","item","view","wait",
		"save","load","menu","new","quit"
	};
	bool configured = false;
public:
	Input() {
		std::ifstream file("controls.cfg");
		std::string line, name, key, extra;
		std::string custom(names.size(), '\0');
		while (std::getline(file,line)) {
			std::istringstream row(line);
			if (!(row >> name >> key) || row >> extra || key.size()!=1 || (key[0]>='1' && key[0]<='4') ||
				custom.find(key[0])!=std::string::npos) return;
			auto it = std::find(names.begin(),names.end(),name);
			if (it==names.end() || custom[it-names.begin()]) return;
			custom[it-names.begin()] = key[0];
		}
		if (custom.find('\0')==std::string::npos) {
			keys = custom;
			configured = true;
		}
	}
	bool valid() const { return configured; }
	std::string bindings() const { return keys; }

	Command next(bool choosing=false) const {
		std::string line;
		if (!std::getline(std::cin,line)) return {Command::Quit};
		std::istringstream row(line);
		std::string token, extra;
		if (!(row >> token) || token.size()!=1) return {};
		Command command;
		auto pos = keys.find(token);
		if (pos == std::string::npos) {
			if (!choosing || token[0]<'1' || token[0]>'4') return {};
			command = {Command::Choose, token[0]-'0'};
		} else {
			command.type = Command::Type(pos);
			if (command.type==Command::Item || command.type==Command::Ability ||
				command.type==Command::NewGame) {
				if (!(row >> command.index)) return {};
				if (command.type==Command::NewGame) {
					if (!(row >> command.target.first) || command.index<1 || command.index>3 ||
						command.target.first<0 || command.target.first>2) return {};
				} else if (command.type==Command::Ability && !(row >> std::ws).eof()) {
					if (!(row >> command.target.first >> command.target.second)) return {};
				}
			}
		}
		if (row >> extra) return {};
		return command;
	}
};
