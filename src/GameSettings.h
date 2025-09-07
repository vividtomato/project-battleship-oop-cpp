#ifndef GAMESETTINGS_H
#define GAMESETTINGS_H
#include <vector>

class GameSettings {
public:
    GameSettings();
    int getBoardSize();
    void setBoardSize(int newSize);
    void changeShipAmount(std::vector<std::pair<int, int>>& newShipAmount);
    std::vector<std::pair<int, int>>& getShipAmount();

private:
    int boardSize = 10;
    std::vector<std::pair<int, int>> shipAmount;
};


#endif
