#include "game.h"
#include <iostream>
#include <string>
#include <exception>

int main(){
    try {
        std::string fieldFilename;
        std::cout << "введите название поля (оставьте пустым для field.fld): ";
        std::getline(std::cin, fieldFilename);
        if (fieldFilename == ""){
            fieldFilename = "field.fld";
        }
        Game session(fieldFilename);
        session.gameCycle();
    } catch (const char* msg) {
        std::cerr << "Ошибка: " << msg << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}