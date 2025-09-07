#include <iostream>
#include <algorithm>
#include <random>
#include "Skill.h"
#include "InputOutputManager.h"
#include "FlagRegister.h"

DoubleDamageSkill::DoubleDamageSkill(FlagRegister *flagRegister, InputOutputManager* inputOutputManager) {
    this->flagRegister = flagRegister;
    this->inputOutputManager = inputOutputManager;
}

bool DoubleDamageSkill::apply() {
    flagRegister->setFlag(2);
    return true;
}

Skills DoubleDamageSkill::getType() {
    return Skills::DD;
}

ScanSkill::ScanSkill(Board *opponentBoard, InputOutputManager *inputOutputManager) {
    this->opponentBoard = opponentBoard;
    this->inputOutputManager = inputOutputManager;
}

bool ScanSkill::apply() {
    std::pair<int, int> coordinates = inputOutputManager->inputCellCoordinates(*this->opponentBoard);
    int x = coordinates.first;
    int y = coordinates.second;
    for (int i = x; i < std::min(x + 2, opponentBoard->getWidth()); i++) {
        for (int j = y; j < std::min(y + 2, opponentBoard->getWidth()); j++) {
            opponentBoard->getCell(i,j).setKnown();
        }
    }
    return true;
}

Skills ScanSkill::getType() {
    return Skills::Scan;
}

bool RandomSegmentSkill::apply() {
    std::vector<std::pair<int, int>> cells;
    for (int x = 0; x < opponentBoard->getWidth(); x++) {
        for (int y = 0; y < opponentBoard->getWidth(); y++) {
            if(opponentBoard->getCell(x,y).getStatus() != Cell::Status::ship)
                continue;
            if(opponentBoard->getCell(x,y).getShip().getSegmentState(opponentBoard->getCell(x,y).getSegmentIndex()) == Ship::State::destroyed)
                continue;
            cells.emplace_back(std::make_pair(x,y));
        }
    }
    std::shuffle(cells.begin(), cells.end(), std::mt19937{std::random_device{}()});
    for (std::pair<int, int>& cell: cells) {
        int x = cell.first;
        int y = cell.second;
        opponentBoard->getCell(x,y).setKnown();
        if (opponentBoard->getCell(x, y).getStatus() == Cell::Status::ship) {
            opponentBoard->attack(x, y);
        }
        return true;
    }
    return true;
}

RandomSegmentSkill::RandomSegmentSkill(Board *opponentBoard, InputOutputManager *inputOutputManager) {
    this->opponentBoard = opponentBoard;
    this->inputOutputManager = inputOutputManager;
}

Skills RandomSegmentSkill::getType() {
    return Skills::RandomShot;
}
