#include "Board.h"
#include "Cell.h"
#include "../LB2_DONE/Exceptions.h"
#include <iostream>

Board::Board(int width) {
    this->width = width;
    this->board = std::vector<std::vector<Cell>>(width);
    for (int i = 0; i < width; i++) {
        this->board[i] = std::vector<Cell>(width);
    }
}

int Board::getWidth() const {
    return this->width;
}

Cell& Board::getCell(int x, int y) {
    return this->board[x][y];
}

void Board::placeShip(Ship& ship, int x, int y) {
    if (x > this->width || x < 0 || y > this->width || y < 0) {
        throw OutsideBoardException();
    }
    placeCheck(ship.getOrientation(), ship.getLength(), x, y);
    for (int segment = 0; segment < ship.getLength(); segment++) {
        int placeX = x + (ship.getOrientation() == Ship::Orientation::horizontal? segment : 0);
        int placeY = y + (ship.getOrientation() == Ship::Orientation::horizontal? 0 : segment);
        board[placeX][placeY].setShip(ship, segment);
    }
    ship_c++;
}


bool Board::attack(int x, int y) {
    board[x][y].setKnown();
    if (board[x][y].getStatus() == Cell::Status::ship) {
        if (board[x][y].getShip().getSegmentState(board[x][y].getSegmentIndex()) == Ship::State::destroyed)
            return true;
        board[x][y].getShip().hit(board[x][y].getSegmentIndex());
        /*if (board[x][y].getShip().hit(board[x][y].getSegmentIndex())) {
            if (board[x][y].getShip().getSegmentState(board[x][y].getSegmentIndex()) == Ship::State::destroyed)
                board[x][y].setStatus(Cell::Status::empty);
        }*/
        return true;
    }
    std::cout << "Клетка " << x << ":" << y << " пуста" << std::endl;
    return true;
}

// Конструктор копирования
Board::Board(const Board& source) : width(source.width), board(width, std::vector<Cell>(width)) {
    std::vector<std::vector<bool>> processed(width, std::vector<bool>(width, false));

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < width; j++) {
            if (!processed[i][j] && source.board[i][j].getStatus() == Cell::Status::ship) {
                Ship& sourceShip = source.board[i][j].getShip();
                int shipLength = sourceShip.getLength();
                Ship::Orientation shipOrientation = sourceShip.getOrientation();
                Ship* newShip = new Ship(shipLength, shipOrientation);

                for (int k = 0; k < shipLength; k++) {
                    if (shipOrientation == Ship::Orientation::horizontal) {
                        board[i + k][j].setShip(*newShip, k);
                        processed[i + k][j] = true;
                    } else {
                        board[i][j + k].setShip(*newShip, k);
                        processed[i][j + k] = true;
                    }
                }
            }
        }
    }
}


// Конструктор перемещения
Board::Board(Board&& source) noexcept {
    this->width = source.width;
    this->board = std::move(source.board);
    source.width = 0;
    source.board.clear();
}

// Оператор присваивания (копирование)
Board& Board::operator=(const Board& source) {
    if (this == &source) {
        return *this;
    }

    // Очищаем текущие динамически выделенные Ship
    for (auto& row : board) {
        for (Cell& cell : row) {
            if (cell.getStatus() == Cell::Status::ship) {
                delete &cell.getShip();
            }
        }
    }

    // Пересоздаем доску и копируем данные
    width = source.width;
    board = std::vector<std::vector<Cell>>(width, std::vector<Cell>(width));
    std::vector<std::vector<bool>> processed(width, std::vector<bool>(width, false));

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < width; j++) {
            if (!processed[i][j] && source.board[i][j].getStatus() == Cell::Status::ship) {
                Ship& sourceShip = source.board[i][j].getShip();
                int shipLength = sourceShip.getLength();
                Ship::Orientation shipOrientation = sourceShip.getOrientation();
                Ship* newShip = new Ship(shipLength, shipOrientation);

                for (int k = 0; k < shipLength; k++) {
                    if (shipOrientation == Ship::Orientation::horizontal) {
                        board[i + k][j].setShip(*newShip, k);
                        processed[i + k][j] = true;
                    } else {
                        board[i][j + k].setShip(*newShip, k);
                        processed[i][j + k] = true;
                    }
                }
            }
        }
    }
    return *this;
}


// Оператор присваивания (перемещение)
Board& Board::operator=(Board&& source) noexcept {
    if (this == &source) {
        return *this;
    }
    for (std::vector<Cell>& row : this->board) {
        row.clear();
    }
    this->board.clear();
    this->width = source.width;
    this->board = std::move(source.board);
    source.width = 0;
    source.board.clear();
    return *this;
}

void Board::placeCheck(Ship::Orientation orientation, int length, int x, int y) {
    for (int segment = -1; segment < length + 1; segment++) {
        int checkX = x + (orientation == Ship::Orientation::horizontal ? segment : 0);
        int checkY = y + (orientation == Ship::Orientation::horizontal ? 0 : segment);
        if (checkX >= 0 && checkX < this->width && checkY >= 0 && checkY < this->width) {
            if (board[checkX][checkY].getStatus() != Cell::Status::empty) {
                if (orientation == Ship::Orientation::vertical)
                    std::cout << "Клетка " << checkX << ":" << checkY << " (сверху/снизу) занята кораблём" << std::endl;
                else
                    std::cout << "Клетка " << checkX << ":" << checkY << " (слева/справа) занята кораблём" << std::endl;
                throw NoSpaceException();
            }
            if (orientation == Ship::Orientation::horizontal) {
                if (checkY < this->width - 1) {
                    if(board[checkX][checkY + 1].getStatus() != Cell::Status::empty) {
                        std::cout << "Клетка " << checkX << ":" << checkY+1 << " (сверху) занята" << std::endl;
                        throw NoSpaceException();
                    }
                }
                if (checkY > 0)
                    if (board[checkX][checkY - 1].getStatus() != Cell::Status::empty) {
                        std::cout << "Клетка " << checkX << ":" << checkY-1 << " (снизу) занята" << std::endl;
                        throw NoSpaceException();
                }
            }
            else {
                if (checkX > 0) {
                    if (board[checkX - 1][checkY].getStatus() != Cell::Status::empty) {
                        std::cout << "Клетка " << checkX-1 << ":" << checkY << " (слева) занята" << std::endl;
                        throw NoSpaceException();
                    }
                }
                if(checkX < this->width - 1 ) {
                    if (board[checkX + 1][checkY].getStatus() != Cell::Status::empty) {
                        std::cout << "Клетка " << checkX+1 << ":" << checkY << " (справа) занята" << std::endl;
                        throw NoSpaceException();
                    }
                }
            }
        }
        else if (segment > -1 && segment < length) {
            std::cout << "Корабль выходит за поле на " << checkX << ":" << checkY << " :(" << std::endl;
            throw OutsideBoardException();
        }
    }
}

int Board::getShipCount() const{
    return ship_c;
}
