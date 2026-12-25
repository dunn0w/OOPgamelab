#include "fieldIO.h"

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include "cell.h"

fieldIO::fieldIO(std::istream& input) {
    std::string line;
    if (!(input >> width >> height >> line) || line != "-----" ||
        width < 1 || height < 1 || width > 100 || height > 100)
        throw std::runtime_error("Неверный размер поля");
    for (int i = 0; i < height; ++i) {
        if (!(input >> line) || int(line.size()) != width ||
            line.find_first_not_of(".#*") != std::string::npos)
            throw std::runtime_error("Ошибка строки поля");
        field.emplace_back();
        for (char c : line) field.back().emplace_back(c);
    }
    if (!(input >> line) || line != "-----")
        throw std::runtime_error("Нет разделителя поля");
    std::vector<std::vector<bool>> occupied(height, std::vector<bool>(width));
    char type;
    int x, y;
    while (input >> type) {
        int size = type == 'F' ? 2 : 1;
        if (!(input >> x >> y) || std::string("PETF").find(type) == std::string::npos ||
            x < 0 || y < 0 || x > height-size || y > width-size)
            throw std::runtime_error("Ошибка координат");
        for (int i=x; i<x+size; ++i)
            for (int j=y; j<y+size; ++j) {
                if (occupied[i][j] || !field[i][j].info())
                    throw std::runtime_error("Клетка занята");
                occupied[i][j] = true;
            }
        entities[type].emplace_back(x,y);
    }
    if (entities['P'].size()!=1 || entities['E'].empty())
        throw std::runtime_error("Нужны один игрок и хотя бы один враг");
}

fieldIO::fieldIO(){

}


std::vector<std::vector<Cell>> fieldIO::retField(){
    return this->field;
}

std::pair<int, int> fieldIO::findPlayerPos(){
    if (this->entities['P'].size() == 0){
        throw("Игрок не найден");
    }
    if (this->entities['P'].size() > 1){
        throw("Найдено два игрока");
    }
    return this->entities['P'][0];
}

std::vector<std::pair<int, int>> fieldIO::findEnemiesPos(){
    return this->entities['E'];
}

std::vector<std::pair<int, int>> fieldIO::findTeammatesPos(){
    return this->entities['T'];
}

std::vector<std::pair<int, int>> fieldIO::findFactoriesPos(){
    return this->entities['F'];
}

char fieldIO::getCell(std::pair<int, int> position){
    return this->field[position.first][position.second].symbol();
}

int fieldIO::getHeight(){
    return this->height;
}

int fieldIO::getWidth(){
    return this->width;
}

void fieldIO::changeCells(std::pair<int, int> start, std::pair<int, int> destination){
    Cell t = this->field[start.first][start.second];
    this->field[start.first][start.second] = this->field[destination.first][destination.second];
    this->field[destination.first][destination.second] = t;
}

void fieldIO::groundUpCell(std::pair<int, int> position){
    this->field[position.first][position.second].groundUp();
}

void fieldIO::visitCell(std::pair<int, int> position){
    this->field[position.first][position.second].visit();
}

void fieldIO::factorifyCell(std::pair<int, int> position){
    this->field[position.first][position.second].factorify();
}

bool fieldIO::isCellStayable(std::pair<int, int> position){
    return this->field[position.first][position.second].info();
}

void fieldIO::addCellStatus(std::pair<int,int> pos, const CellStatusRecipe& r){
    this->field[pos.first][pos.second].addCellStatus(r);
}

bool fieldIO::popRandomCellStatus(std::pair<int,int> pos, CellStatusRecipe& out){
    return this->field[pos.first][pos.second].popRandomCellStatus(out);
}