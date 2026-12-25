#pragma once
#include "game.h"
#include "fixedLevels.h"
#include "randomLevels.h"
#include <fstream>
#include <iomanip>
#include <filesystem>

class Save {
	unsigned seed = 0;
	int mode = 0, difficulty = 0;
	std::vector<std::string> maps;
	std::vector<Command> history;

	std::unique_ptr<Session> create() const {
		switch (mode) {
			case 1: return std::make_unique<Game<FixedLevels>>(seed,difficulty,maps);
			case 2: return std::make_unique<Game<RandomLevels<3>>>(seed,difficulty,maps);
			case 3: return std::make_unique<Game<RandomLevels<0>>>(seed,difficulty,maps);
			default: throw std::runtime_error("Неизвестный режим");
		}
	}

	unsigned checksum(const std::string& data) const {
		unsigned hash = 2166136261u;
		for (unsigned char c : data) hash = (hash ^ c)*16777619u;
		return hash;
	}

	std::string read(const std::string& path) const {
		std::ifstream file(path, std::ios::binary);
		if (!file) throw std::runtime_error("Не удалось открыть " + path);
		return {std::istreambuf_iterator<char>(file), {}};
	}
public:
	std::unique_ptr<Session> start(int variant, int power) {
		seed = std::random_device{}();
		mode = variant;
		difficulty = power;
		if (mode == 1) maps = {read("field.fld"), read("field2.fld")};
		return create();
	}

	void record(Command command) { history.push_back(command); }

	void write() const {
		std::ostringstream data;
		data << "OOP3 " << mode << ' ' << difficulty << ' ' << seed << '\n';
		for (const auto& map : maps) data << std::quoted(map) << '\n';
		for (const auto& c : history)
			data << c.type << ' ' << c.index << ' ' << c.target.first << ' ' << c.target.second << '\n';
		std::ofstream file("game.tmp", std::ios::binary);
		file << checksum(data.str()) << '\n' << data.str();
		file.close();
		if (!file) throw std::runtime_error("Ошибка записи");
		std::filesystem::rename("game.tmp", "game.sav");
	}

	// Rebuild a separate session. The caller swaps it in only after full replay.
	std::unique_ptr<Session> load() {
		auto bytes = read("game.sav");
		std::istringstream input(bytes);
		unsigned check;
		std::string version;
		std::runtime_error invalid("Некорректное сохранение");
		if (!(input >> check) || input.get() != '\n' ||
			checksum(bytes.substr(input.tellg())) != check ||
			!(input >> version >> mode >> difficulty >> seed) ||
			version != "OOP3" || difficulty < 0 || difficulty > 2) throw invalid;
		if (mode == 1) {
			maps.resize(2);
			for (auto& map : maps) if (!(input >> std::quoted(map))) throw invalid;
		}
		auto candidate = create();
		while (!(input >> std::ws).eof()) {
			int type;
			Command c;
			if (!(input >> type >> c.index >> c.target.first >> c.target.second) ||
				type < 0 || type > Command::Choose) throw invalid;
			c.type = Command::Type(type);
			if (!candidate->apply(c) || candidate->state()!=Session::Playing) throw invalid;
			record(c);
		}
		return candidate;
	}
};
