#include "gui.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "fieldIO.h"
#include "entity.h"
#include "player.h"


void GUI::viewField(fieldIO& field, std::pair<int, int> playerPos, int fov, const std::map<std::pair<int, int>, Entity>& robots, int type){
    std::this_thread::sleep_for(std::chrono::nanoseconds(1000000000));
    std::cout << std::endl;
    std::vector<std::vector<Cell>> ret = field.retField();

    
    for (int ix = std::max(0, playerPos.first-fov+1); ix < std::min(playerPos.first+fov, (int)ret.size()); ix++){
        for (int jx = std::max(0, playerPos.second-fov+1); jx < std::min(playerPos.second+fov, (int)ret[0].size()); jx++){
            field.visitCell({ix, jx});
        }
    }
    for (long unsigned int i = 0; i < ret.size()+2; i++){
        std::cout << '=';
    }
    std::cout << '\n';
    for (long unsigned int i = 0; i < ret.size(); i++){
        std::cout << '|';
        for (long unsigned int j = 0; j< ret[i].size(); j++){
            bool shown = false;
            if (playerPos.first+fov<=(int)i || playerPos.first-fov>=(int)i || playerPos.second+fov<=(int)j || playerPos.second-fov>=(int)j){
                if (!ret[i][j].isVisited() || ret[i][j].info() == true){
                    std::cout << ' ';
                    shown = true;
                }
            }
            if (std::pair<int, int>{i, j} == playerPos){
                std::cout << 'P';
                shown = true;
            }
            if (shown == false){
                for (auto& pos : robots) {
                    if (pos.second.getCoords() == std::pair<int, int>{i, j}){
                        if (pos.second.isEnemy()){
                            if (type == 1){
                                std::cout << "\e[1;31mE\e[0m";
                            } else {
                                std::cout << "E";
                            }
                        } else {
                            std::cout << 'T';
                        }
                        shown = true;
                    }
                }
            }
            if (shown == false){
                if (type <= 1){
                    std::cout << ret[i][j].symbol();
                }
                if (type == 2){
                    if (ret[i][j].info() == false){
                        std::cout << "\e[1;31m" << ret[i][j].symbol() << "\e[0m";
                    } else {
                        std::cout << ret[i][j].symbol();
                    }
                }
                if (type == 3){
                    if (ret[i][j].hasCellStatuses() == true){
                        std::cout << "\e[1;31m" << ret[i][j].symbol() << "\e[0m";
                    } else {
                        std::cout << ret[i][j].symbol();
                    }
                }
            }
        }
        std::cout << '|';
        std::cout << std::endl;
    }
    for (long unsigned int i = 0; i < ret.size()+2; i++){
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
            std::cout << "YOU ARE KILLED!!!\nGAME OVER!!!";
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

std::string GUI::input(){
    std::string commands = "NSWEaqmi";
    std::string inp;
    std::cout << "> ";
    std::getline(std::cin, inp);
    for (long unsigned int i = 0; i < inp.length(); i++){
        bool norm = false;
        for (long unsigned int j = 0; j < commands.length(); j++){
            if (inp[i] == commands[j]){
                norm = true;
            }
        }
        if (norm == false){
            std::cout << "NO SUCH A COMMAND, TRY AGAIN!\n> ";
            inp = this->input();
        }
    }
    return inp;
}

int GUI::getAbility(const Player& player){
    std::cout << "abilities:\n";
    for (int i = 0; i < player.getAbilityCount(); i++){
        std::cout << "  " << (i + 1) << ": " << player.getAbilityName(i) << "\n";
    }
    int num = 0;
    std::cout << "ability number: ";
    std::cin >> num;
    std::cin.ignore();
    return num - 1;
}

std::pair<int, int> GUI::getCoords() {
    std::pair<int, int> target = {-1, -1};
    std::cout << "target (row column): ";
    std::cin >> target.first >> target.second;
    std::cin.ignore();
    return target;
}

int GUI::selectPwrUp(){
    std::cout << "abilities to power up:\n  1: Heal\n  2: Teleport\n  3: RoundPush\n  4: Shoot\n";
    int r;
    std::cout << "select: ";
    std::cin >> r;
    if (r <= 0 || r > 4)
        std::cout << "unsupported\n";
    std::cin.ignore();
    return r;
}

void GUI::showInventory(const Player& player) {
    std::cout << "inventory:\n";
    for (int i = 0; i < player.getItemsCount(); i++) {
        std::cout << "  " << (i + 1) << ": " << player.getItemName(i) << "\n";
    }
}

int GUI::getItemIndex(const Player& player) {
    if (player.getItemsCount() == 0) {
        std::cout << "inventory is empty\n";
        return -1;
    }

    int r = 0;
    while (r <= 0 || r > player.getItemsCount()) {
        std::cout << "item number: ";
        std::cin >> r;
        if (r <= 0 || r > player.getItemsCount()) {
            std::cout << "unsupported\n";
        }
    }
    std::cin.ignore();
    return r - 1;
}