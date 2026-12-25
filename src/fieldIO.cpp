#include "fieldIO.h"

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include "cell.h"

fieldIO::fieldIO(const std::string& filename) {
    std::ifstream input(filename);

    this->entities['P'] = std::vector<std::pair<int, int>>{};
    this->entities['E'] = std::vector<std::pair<int, int>>{};
    this->entities['T'] = std::vector<std::pair<int, int>>{};
    this->entities['F'] = std::vector<std::pair<int, int>>{};
    if (!input.is_open()) {
        throw("Не удалось открыть файл с полем");
        return;
    }

    std::string line;
    int h = 0;
    int height, width;
    input >> width;
    input >> height;
    //std::cout << width << ' ' << height << std::endl;
    std::getline(input, line);
    std::getline(input, line);
    while (std::getline(input, line)) {
        //std::cout << line << std::endl;
        
        if (line == "-----"){
            break;
        }
        if (h >= height) {
            break;
        }
        h++;
        std::vector<Cell> row;
        for (long unsigned int i = 0; i < line.length(); i++){
            if (i >= (long unsigned int)width){
                break;
            }
            row.push_back(Cell(line[i]));
        }
        this->field.push_back(row);
    }
    this->height = (int)this->field.size();
    this->width = this->field.empty() ? 0 : (int)this->field[0].size();

    while (std::getline(input, line)) {
        if (line.empty()){
            continue;
        }
        char type;
        int x, y;
        std::istringstream iss(line);
        iss >> type >> x >> y;
        if (type == 'F'){
            if (x < width-1 && y < height-1){
                this->entities[type].push_back(std::pair<int, int>{x, y});
            }
        } else if (x < width && y < height){
            this->entities[type].push_back(std::pair<int, int>{x, y});
        }
    }

    input.close();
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