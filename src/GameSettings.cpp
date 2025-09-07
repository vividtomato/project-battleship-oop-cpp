#include "GameSettings.h"
#include "GameState.h"

GameSettings::GameSettings() {
    this->shipAmount.emplace_back(1, 4);
    this->shipAmount.emplace_back(2, 3);
    this->shipAmount.emplace_back(3, 2);
    this->shipAmount.emplace_back(4, 1);
}

void GameSettings::changeShipAmount(std::vector<std::pair<int, int>>& newShipAmount) {
    this->shipAmount = newShipAmount;
}


int GameSettings::getBoardSize() {
    return this->boardSize;
}

void GameSettings::setBoardSize(int newSize) {
    this->boardSize = newSize;
}

std::vector<std::pair<int, int>> &GameSettings::getShipAmount() {
    return this->shipAmount;
}
