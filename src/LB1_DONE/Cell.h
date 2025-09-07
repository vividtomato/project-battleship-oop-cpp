#ifndef CELL_H
#define CELL_H

#include "Ship.h"

class Cell {
public:
    enum class Status { empty, ship };

    Cell();
    ~Cell() = default;

    int getSegmentIndex() const;
    Status getStatus() const;
    void setStatus(Status newStatus);
    void setShip(Ship& new_ship, int index);
    Ship& getShip() const;
    bool nullShip() const;
    void setKnown();
    void setUnknown();
    bool isUnknownCell() const;

private:
    Status status;
    Ship* ship;
    int segmentIndex;
    bool isUnknown = true;
};

#endif
