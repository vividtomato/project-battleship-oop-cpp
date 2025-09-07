#include <iostream>
#include "Ship.h"

Ship::Ship(int length, Orientation orientation) {
    if (length < 1 || length > 4) {
        throw std::invalid_argument("Длина корабля должна быть от 1 до 4.");
    }
    this->length = length;
    this->orientation = orientation;
    segments.resize(length, 2);
}

bool Ship::hit(int segmentIndex) {
    if (segments[segmentIndex] > 0) {
        segments[segmentIndex]--;
        return true;
    } else {
        std::cout << "Сегмент уже уничтожен." << std::endl;
        return false;
    }
}

Ship::State Ship::getSegmentState(int segmentIndex) const {
    if (segmentIndex < 0 || segmentIndex >= this->length) {
        throw std::out_of_range("Неверный индекс сегмента.");
    }
    switch (segments[segmentIndex]) {
        case 0: return Ship::State::destroyed;
        case 1: return Ship::State::damaged;
        case 2: return Ship::State::intact;
    }
}

bool Ship::isDestroyed() const {
    for (int segment : segments) {
        if (segment) {
            return false;
        }
    }
    return true;
}

Ship::Orientation Ship::getOrientation() const {
    return this->orientation;
}

void Ship::setSegmentState(int i, Ship::State s) {
    switch (s) {
        case Ship::State::destroyed: segments[i] = 0;
        break;
        case Ship::State::damaged: segments[i] = 1;
        break;
        case Ship::State::intact: segments[i] = 2;
        break;
    }
}

int Ship::getLength() const {
    return this->length;
}

void Ship::setOrientation(Ship::Orientation orientation) {
    this->orientation = orientation;
}
