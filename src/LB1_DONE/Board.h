#ifndef BOARD_H
#define BOARD_H
#include <vector>
#include "Cell.h"

class Board {
public:
    Board(int width);
    ~Board()=default;

    int getWidth() const;
    int getShipCount() const;
    void placeShip(Ship& ship, int x, int y);
    bool attack(int x, int y);
    Cell& getCell(int x, int y);

    Board(const Board& source);
    Board(Board&& source) noexcept;
    Board& operator = (const Board& source);
    Board& operator = (Board&& source) noexcept;

private:
    int width;
    std::vector<std::vector<Cell>> board;
    void placeCheck(Ship::Orientation orientation, int length, int x, int y);
    int ship_c = 0;
};

#endif
