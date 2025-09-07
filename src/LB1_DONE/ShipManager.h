#ifndef SHIPMANAGER_H
#define SHIPMANAGER_H

#include <vector>
#include "Ship.h"

class ShipManager {
    public:
        ShipManager(const std::vector<std::pair<int, int>>& new_ships);
        ShipManager(std::vector<Ship*>& vec);
        ~ShipManager();
        std::vector<std::vector<Ship*>>& getShipList();
        int countDead();
        int getSize();
    private:
        std::vector<std::vector<Ship*>> shipList;
};

#endif
