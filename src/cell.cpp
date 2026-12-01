#include "cell.h"
#include <iostream>
#include <cstdlib>
#include <vector>

Cell::Cell(char type){
    this->type = type;
    this->passable = type!='#';
};

bool Cell::info() const{
    return this->passable;
}

char Cell::symbol() const{
    return this->type;
}

void Cell::groundUp(){
    this->type = '.';
}

void Cell::visit(){
    this->visited = true;
}

bool Cell::isVisited(){
    return this->visited;
}

void Cell::factorify(){
    this->factory = true;
    this->type = 'F';
    this->passable = false;
}

void Cell::addCellStatus(const CellStatusRecipe& r){ this->cellStatuses.push_back(r); }

bool Cell::hasCellStatuses() const { return !this->cellStatuses.empty(); }

bool Cell::popRandomCellStatus(CellStatusRecipe& out){
    if (this->cellStatuses.empty()) return false;
    size_t k = std::rand() % this->cellStatuses.size();
    out = this->cellStatuses[k];
    this->cellStatuses.erase(this->cellStatuses.begin() + k);
    return true;
}

bool Cell::isFactory(){
    return this->factory;
}