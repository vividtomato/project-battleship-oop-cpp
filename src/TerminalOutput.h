#ifndef TERMINAL_O_H
#define TERMINAL_O_H
#include "LB1_DONE/Board.h"
#include <vector>
#include <string>

class TerminalOutput{
public:
    void draw(Board& bp, Board& ba, std::vector<std::string>& info);
private:
    void outBoards(Board& b1, Board& b2);
    void printBoardRow(Board &board, int y, bool isPlayer);
};
#endif
