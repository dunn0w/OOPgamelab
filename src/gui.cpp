#include "gui.h"
#include <iostream>

#include <string>
#include "fieldIO.h"
#include "entity.h"
#include "player.h"


void GUI::viewField(fieldIO& field, std::pair<int, int> playerPos, int fov, const std::map<std::pair<int, int>, Entity>& robots, int type){

    std::cout << std::endl;
    std::vector<std::vector<Cell>> ret = field.retField();

    
    for (int ix = std::max(0, playerPos.first-fov+1); ix < std::min(playerPos.first+fov, (int)ret.size()); ix++){
        for (int jx = std::max(0, playerPos.second-fov+1); jx < std::min(playerPos.second+fov, (int)ret[0].size()); jx++){
            field.visitCell({ix, jx});
        }
    }
    for (long unsigned int i = 0; i < ret[0].size()+2; i++){
        std::cout << '=';
    }
    std::cout << '\n';
    for (long unsigned int i = 0; i < ret.size(); i++){
        std::cout << '|';
        for (long unsigned int j = 0; j< ret[i].size(); j++){
            std::pair<int,int> pos{i,j};
            auto& cell = ret[i][j];
            if (std::abs(playerPos.first-int(i))>=fov || std::abs(playerPos.second-int(j))>=fov) {
                if (!cell.isVisited() || cell.info()) {
                    std::cout << ' ';
                    continue;
                }
            }
            auto robot = robots.find(pos);
            if (pos == playerPos) std::cout << theme.draw(type,'P',false);
            else if (robot != robots.end())
                std::cout << theme.draw(type,robot->second.isEnemy() ? 'E' : 'T',false);
            else std::cout << theme.draw(type,cell.symbol(),type==3 && cell.hasCellStatuses());
        }
        std::cout << '|';
        std::cout << std::endl;
    }
    for (long unsigned int i = 0; i < ret[0].size()+2; i++){
        std::cout << '=';
    }
    std::cout << '\n';
}


void GUI::viewInfo(const Player& player){
    std::cout << "HP: " << player.getHP() << "/" << player.getMaxHP() << " | ";
    std::cout << "energy: " << player.getEnergy() << " | ";
    std::cout << "EXP: " << player.getEXP() << "/" << player.getEXPtoLvlUp() << " | ";
    std::cout << "attack: " << player.getEffectiveAttack() << "\n";
    if (player.getStatusCount() != 0){
        std::cout << "statuses: ";
        for (int i = 0; i < player.getStatusCount(); i++){
            std::cout << player.getStatusName(i) << " ";
        }
        std::cout << '\n';
    }
}

void GUI::showMsg(int code){
    switch (code){
        case 1:
            std::cout << "PUNISH!!!\n";
            break;
        case 2:
            std::cout << "KILL!!!\n";
            break;
        case 3:
            std::cout << "HEAL!!!\n";
            break;
        case 4:
            std::cout << "HEALTH FILLED!!!\n";
            break;
        case 5:
            std::cout << "YOU ARE KILLED!!!\nGAME OVER!!!\n";
            break;
        case 6:
            std::cout << "NO SUCH AN ABILITY!!!\n";
            break;
        case 7:
            std::cout << "LACK OF ENERGY!!!\n";
            break;
        case 8:
            std::cout << "HEALED!!!\n";
            break;
        case 9:
            std::cout << "WRONG TELEPORT COORDINATES!!!\n";
            break;
        case 10:
            std::cout << "TELEPORTED!!!\n";
            break;
        case 11:
            std::cout << "ROUNDPUSHED!!!\n";
            break;
        case 12:
            std::cout << "WRONG SHOOT COORDINATES!!!\n";
            break;
        case 13:
            std::cout << "SHOOTED!!!\n";
            break;
        case 14:
            std::cout << "HEAL UPGRADED!!!\n";
            break;
        case 15:
            std::cout << "TELEPORT UPGRADED!!!\n";
            break;
        case 16:
            std::cout << "ROUNDPUSH UPGRADED!!!\n";
            break;
        case 17:
            std::cout << "SHOOT UPGRADED!!!\n";
            break;
        case 18:
            std::cout << "NEW ABILITY!!!\n";
            break;
        case 19:
            std::cout << "YOU CAN'T MOVE!!!\n";
            break;
        case 20:
            std::cout << "YOU CAN'T USE ABILITIES!!!\n";
            break;
        case 21:
            std::cout << "choose another option\n";
            break;
        case 22:
            std::cout << "mode changed\n";
            break;
        default:
            std::cout << "FILLER\n";
            break;
    }
}

void GUI::showInventory(const Player& player) {
    std::cout << "inventory:\n";
    for (int i = 0; i < player.getItemsCount(); i++) {
        std::cout << "  " << (i + 1) << ": " << player.getItemName(i) << "\n";
    }
}

void GUI::message(const std::string& text) {
    std::cout << text << '\n';
}

void GUI::show(Session* game) {
    if (!game) {
        std::cout << keys[Command::NewGame] << " режим сложность — новая игра, "
                  << keys[Command::Load] << " — загрузить, " << keys[Command::Quit] << " — выход\n"
                  << "Режим 1 — из файлов, 2 — три случайных, 3 — бесконечный\n"
                  << "Сложность 0 — обычная, 1 — повышенная, 2 — высокая\n> ";
        return;
    }
    const Player& p = game->hero();
    std::cout << "Уровень " << game->number() << " | Ранг " << p.rank() << '\n';
    if (game->rules() & Session::Single) message("Одна способность за ход");
    if (game->rules() & Session::RandomStatus) message("Случайный статус каждый ход");
    if (game->rules() & Session::Keep) message("Статусы сохраняются между уровнями");
    if (game->rules() & Session::NoUpgrade) message("Улучшения запрещены");
    viewField(game->board(), p.getCoords(), p.getFov(), game->units(), game->mode());
    viewInfo(p);
    for (int i=0; i<p.getAbilityCount(); ++i)
        std::cout << i+1 << ") " << p.getAbilityName(i) << ' ';
    std::cout << '\n';
    showInventory(p);
    if (game->choosing()) message("Выберите способность  1 Heal  2 Teleport  3 RoundPush  4 Shoot");
    else std::cout << keys.substr(0,4) << " — ↑↓←→, " << keys[Command::Wait] << " — ждать, "
                   << keys[Command::Ability] << " номер [строка столбец], "
                   << keys[Command::Item] << " номер, " << keys[Command::View] << " — вид\n";
    std::cout << keys[Command::Save] << " — сохранить, " << keys[Command::Load]
              << " — загрузить, " << keys[Command::Menu] << " — меню\n> ";
}

void GUI::feedback(const Session& game) {
    if (game.message()) showMsg(game.message());
    if (game.state()==Session::Won) message("Победа!");
    if (game.state()==Session::Lost) showMsg(5);
}
