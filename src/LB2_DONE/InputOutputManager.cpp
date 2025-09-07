#include <iostream>
#include "InputOutputManager.h"
#include "Exceptions.h"

std::pair<int, int> KeyboardInputOutputManager::inputCellCoordinates(Board& board)  {
    int x, y;
    bool correct = false;
    while (!correct) {
        try {
            this->printOut("Введите координаты в формате (x y): ");
            std::cin >> x >> y;
            if (x < 0 || x >= board.getWidth() || y < 0 || y >= board.getWidth())
                throw OutsideBoardException();
            correct = true;
        }
        catch (const OutsideBoardException& exception) {
            this->printOut(exception.what());
            this->printOut(std::to_string('n') + "Введите повторно!");
        }
    }
    return std::make_pair(x, y);
}

std::pair<char, std::pair<int, int>> KeyboardInputOutputManager::inputPlaceCoordinates(Board& board) {
    char orientation = ' ';
    int x = -1;
    int y = -1;
    bool correct = false;
    this->printOut("Введите ориентацию корабля (v/h): ");
    orientation = inputOrientation();
    while (!correct) {
        try {
            this->printOut( "Введите координаты в формате (x y): ");
            std::pair<int, int> temp = this->inputCellCoordinates(board);
            x = temp.first;
            y = temp.second;
            correct = true;
        }
        catch (const OutsideBoardException& exception) {
            this->printOut(exception.what());
            this->printOut("Введите повторно!");
        }
    }
    return std::make_pair(orientation, std::make_pair(x, y));
}

bool KeyboardInputOutputManager::inputYN() {
    char result = ' ';
    std::cin >> result;
    while (result != 'y' && result != 'n') {
        std::cout << "Некорректно! Введите повторно" << std::endl;
        std::cin >> result;
    }
    return result == 'y';
}

void KeyboardInputOutputManager::printOut(std::string output) {
    std::cout << output << std::endl;
}

char KeyboardInputOutputManager::inputOrientation() {
    char orientation = ' ';
    while(orientation != 'v' && orientation != 'h') {
        std::cin >> orientation;
        this->printOut("Некорректная ориентация. Введите повторно.");
    }
    return orientation;
}

std::pair<int, int> ArgumentInputOutputManager::inputCellCoordinates(Board& board)  {
    if (args.size() < 2) {
        throw NotEnoughSkillArguments();
    }
    int x = args[0];
    int y = args[1];
    if (x < 0 || x >= board.getWidth() || y < 0 || y >= board.getWidth())
        throw OutsideBoardException();
    return std::make_pair(x, y);
}

std::pair<char, std::pair<int, int>> ArgumentInputOutputManager::inputPlaceCoordinates(Board &board) {
    std::pair<char, std::pair<int, int>> temp = std::make_pair(args[0], std::make_pair(args[1], args[2]));
    return temp;
}

bool ArgumentInputOutputManager::inputYN() {
    return this->args[0];
}

void ArgumentInputOutputManager::printOut(std::string output) {
}

char ArgumentInputOutputManager::inputOrientation() {
    return 'v';
}


