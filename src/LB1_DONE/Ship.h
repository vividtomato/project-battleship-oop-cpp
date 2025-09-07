#ifndef SHIP_H
#define SHIP_H

#include <vector>
#include <stdexcept>
#include <string>

class Ship {
public:
    enum class Orientation { horizontal, vertical };
    enum class State { destroyed, damaged, intact };

    Ship(int length, Orientation orientation = Orientation::horizontal);
    ~Ship() = default;

    void setOrientation(Orientation orientation);
    bool hit(int segmentIndex);
    State getSegmentState(int segment_Index) const;
    void setSegmentState(int i, State st);
    bool isDestroyed() const;
    Orientation getOrientation() const;
    int getLength() const;

private:
    int length;
    std::vector<int> segments;
    Orientation orientation;
};

#endif
