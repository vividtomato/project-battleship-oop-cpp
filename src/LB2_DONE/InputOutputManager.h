#ifndef UTIL_H
#define UTIL_H
#include <utility>
#include "../LB1_DONE/Board.h"

class InputOutputManager {
public:
    virtual std::pair<int, int> inputCellCoordinates(Board& board) = 0;
    virtual std::pair<char, std::pair<int, int>> inputPlaceCoordinates(Board& board) = 0;
    virtual char inputOrientation() = 0;
    virtual bool inputYN() = 0;
    virtual void printOut(std::string output) = 0;
    std::vector<int> args;
};

class KeyboardInputOutputManager : public InputOutputManager {
public:
    std::pair<int, int> inputCellCoordinates(Board& board) override;
    std::pair<char, std::pair<int, int>> inputPlaceCoordinates(Board& board) override;
    bool inputYN() override;
    void printOut(std::string output) override;
    char inputOrientation() override;
};

class ArgumentInputOutputManager : public InputOutputManager {
public:
    std::pair<int, int> inputCellCoordinates(Board& board) override;
    std::pair<char, std::pair<int, int>> inputPlaceCoordinates(Board& board) override;
    bool inputYN() override;
    char inputOrientation() override;
    void printOut(std::string output) override;
};

#endif
