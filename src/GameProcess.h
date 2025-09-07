#ifndef GAMEPROCESS_H
#define GAMEPROCESS_H
class GamePhase;
#include "GamePhase.h"
#include "GameSettings.h"
#include "GameState.h"
#include "LB2_DONE/InputOutputManager.h"

class GameProcess {
public:
    GameProcess();
    ~GameProcess();
    void save();
    void load();
    void startNewGame();
    void passCoords(int x, int y);
    void passAffirmation(bool isPositive);

    void changePhase(GamePhase* newPhase);
    GameSettings* getSettings();
    GameState* getState();
    GamePhase* getPhase();
private:
    int prevDead = 0;
    GameSettings* settings;
    GameState* state;
    GamePhase* phase;
};


#endif
