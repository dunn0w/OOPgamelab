#pragma once
#include "input.h"
#include "gui.h"
#include "save.h"

class Application {
	Input input;
	GUI gui{input.bindings()};
	Save save;
	std::unique_ptr<Session> game;
public:
	template<bool Custom>
	void run() {
		gui.setup<Custom>();
		if (!input.valid()) gui.message("Ошибка controls.cfg, используется стандартное управление");
		while (true) {
			gui.show(game.get());
			auto command = input.next(game && game->choosing());
			try {
				if (command.type == Command::Quit) return;
				if (command.type == Command::Menu) game.reset();
				else if (command.type == Command::Load || (!game && command.type==Command::NewGame)) {
					Save candidate;
					game = command.type == Command::Load ? candidate.load() :
						   candidate.start(command.index,command.target.first);
					save = std::move(candidate);
				} else if (game && command.type == Command::Save) {
					save.write();
					gui.message("Игра сохранена");
				} else if (game && game->apply(command)) {
					save.record(command);
					gui.feedback(*game);
					if (game->state()!=Session::Playing) game.reset();
				} else gui.message("Недоступная команда");
			} catch (const std::exception& e) {
				gui.message(e.what());
			}
		}
	}
};
