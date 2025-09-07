#include <iostream>
#include <vector>
#include "Ship.h"
#include "ShipManager.h"

//подавать в формате (длина/размер, количество)
ShipManager::ShipManager(const std::vector<std::pair<int, int>>& new_ships) {
    shipList.resize(4);
    for (const std::pair<int, int>& ship_info : new_ships) {
        int length = ship_info.first;
        int amount = ship_info.second;
        for (int k = 0; k < amount; k++) {
            Ship* new_ship = new Ship(length);
            shipList[length-1].push_back(new_ship);
        }
    }
}

ShipManager::ShipManager(std::vector<Ship*>& ships) {
    shipList.resize(4);
    for (int x = 0; x < ships.size(); x++) {
        shipList[ships[x]->getLength()-1].push_back(ships[x]);
    }
}

std::vector<std::vector<Ship*>>& ShipManager::getShipList() {
    return this->shipList;
}

ShipManager::~ShipManager() {
    for (const auto& row : getShipList()) {
        for (Ship* element : row) {
            delete element;
        }
    }
}

int ShipManager::countDead() {
    int c = 0;
    for (const auto& row : getShipList()) {
        for (Ship* element : row) {
            if (element->isDestroyed())
                c++;
        }
    }
    return c;
}

int ShipManager::getSize() {
    int c = 0;
    for (const auto& row : getShipList()) {
        for (Ship* element : row) {
            c++;
        }
    }
    return c;
}
