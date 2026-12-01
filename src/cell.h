#ifndef CELL_H
#define CELL_H
#include <vector>

enum CellStatusType { CS_SLOW, CS_OVERLOAD, CS_BURN, CS_SHIELD, CS_ITEM };
struct CellStatusRecipe { CellStatusType type; int value; int duration; };

class Cell {
private:
    char type;
    bool passable = true;
    bool visited = false;
    bool factory = false;
    std::vector<CellStatusRecipe> cellStatuses;
public:
    explicit Cell(char type);
    bool info() const;
    char symbol() const;
    void groundUp();
    void visit();
    bool isVisited();
    void factorify();
    bool isFactory();
    void addCellStatus(const CellStatusRecipe& r);
    bool popRandomCellStatus(CellStatusRecipe& out);
    bool hasCellStatuses() const;
    ~Cell() = default;
};


#endif