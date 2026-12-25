#ifndef FIELDIO_H
#define FIELDIO_H

#include <string>
#include <vector>
#include "cell.h"
#include <map>
#include <vector>

class fieldIO {
private:
    std::vector<std::vector<Cell>> field;
    int height;
    int width;
    std::map<char, std::vector<std::pair<int, int>>> entities;
public:
    explicit fieldIO(const std::string& filename);
    explicit fieldIO();
    std::pair<int, int> findPlayerPos();
    std::vector<std::pair<int, int>> findEnemiesPos();
    std::vector<std::pair<int, int>> findTeammatesPos();
    std::vector<std::pair<int, int>> findFactoriesPos();
    std::vector<std::vector<Cell>> retField();
    int getHeight();
    int getWidth();
    char getCell(std::pair<int, int> position);
    void changeCells(std::pair<int, int> start, std::pair<int, int> destination);
    void groundUpCell(std::pair<int, int> position);
    void visitCell(std::pair<int, int> position);
    void factorifyCell(std::pair<int, int> position);
    bool isCellStayable(std::pair<int, int> position);
    void addCellStatus(std::pair<int,int> pos, const CellStatusRecipe& r);
    bool popRandomCellStatus(std::pair<int,int> pos, CellStatusRecipe& out);
    ~fieldIO() = default;
};

#endif