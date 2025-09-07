#include "TerminalOutput.h"
#include <iostream>
void TerminalOutput::draw(Board& bp, Board& ba, std::vector<std::string>& info) {
    system("cls");
    for (int x = 0; x < info.size(); x++) {
        std::cout << info[x] << std::endl;
    }
    outBoards(bp, ba);
}

void TerminalOutput::outBoards(Board& b1, Board& b2) {
    std::cout << "Доски (ваша слева):" << std::endl;

    std::cout << "   ";
    for (int x = 0; x < b1.getWidth(); x++) {
        std::cout << x << "  ";
    }
    std::cout << "     ";
    for (int x = 0; x < b2.getWidth(); x++) {
        std::cout << x << "  ";
    }
    std::cout << std::endl;

    for (int y = 0; y < b1.getWidth(); y++) {
        printBoardRow(b1, y, true);
        std::cout << "   ";
        printBoardRow(b2, y, false);
        std::cout << std::endl;
    }
}

void TerminalOutput::printBoardRow(Board& board, int y, bool isPlayer) {
    for (int x = 0; x < board.getWidth(); x++) {
        if (x == 0)
            std::cout << y << " ";
        Cell& currentCell = board.getCell(x, y);
        if (!currentCell.isUnknownCell() || isPlayer) {
            switch (currentCell.getStatus()) {
                case Cell::Status::ship:
                    switch (currentCell.getShip().getSegmentState(currentCell.getSegmentIndex())) {
                        case Ship::State::damaged:
                            std::cout << " 1 ";
                            break;
                        case Ship::State::intact:
                            std::cout << " 2 ";
                            break;
                        case Ship::State::destroyed:
                            std::cout << " 0 ";
                            break;
                    }
                    break;
                case Cell::Status::empty:
                    std::cout << " ~ ";
                    break;
            }
        } else {
            std::cout << " * ";
        }
    }
}

