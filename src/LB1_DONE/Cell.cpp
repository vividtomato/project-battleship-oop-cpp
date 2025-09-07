#include "Cell.h"

Cell::Cell() {
    this->status = Status::empty;
    this->ship = nullptr;
    this->segmentIndex = 0;
}

int Cell::getSegmentIndex() const {
    return this->segmentIndex;
}

Cell::Status Cell::getStatus() const {
    return this->status;
}

void Cell::setStatus(Status newStatus) {
    this->status = newStatus;
}

void Cell::setShip(Ship& new_ship, int index) {
    this->ship = &new_ship;
    this->status = Status::ship;
    this->segmentIndex = index;
}

bool Cell::nullShip() const {
    if(this->ship)
        return false;
    return true;
}

Ship& Cell::getShip() const {
    return *(this->ship);
}

void Cell::setKnown() {
    this->isUnknown = false;
}

void Cell::setUnknown() {
    this->isUnknown = true;
}

bool Cell::isUnknownCell() const {
    return this->isUnknown;
}
