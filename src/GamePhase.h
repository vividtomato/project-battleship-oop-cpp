#ifndef GAMEPHASE_H
#define GAMEPHASE_H
class GameProcess;
#include "GameProcess.h"
#include <vector>
#include "LB1_DONE/Ship.h"
#include "GameState.h"

class GamePhase {
public:
    virtual ~GamePhase() = default;
    virtual void onLoad(GameProcess* s) = 0;
    virtual void coordsPassed(int x, int y, GameProcess* s) = 0;
    virtual void affirmationPassed(bool res, GameProcess* s) = 0;
    virtual GameState::Phase getType() = 0;
};

class PlayerSetUpPhase : public GamePhase {
public:
    void onLoad(GameProcess* s) override;
    void coordsPassed(int x, int y, GameProcess* s) override;
    void affirmationPassed(bool res, GameProcess* s) override;
    GameState::Phase getType() override;
private:
    int x = -1, y = -1;
    int curShip = 0;
    std::vector<Ship*> ships;
};


class PlayerAttackPhase : public GamePhase {
public:
    void onLoad(GameProcess* s) override;
    void coordsPassed(int x, int y, GameProcess* s) override;
    void affirmationPassed(bool res, GameProcess* s) override;
    GameState::Phase getType() override;
};

class PlayerSkillPhase : public GamePhase {
public:
    void onLoad(GameProcess* s) override;
    void coordsPassed(int x, int y, GameProcess* s) override;
    void affirmationPassed(bool res, GameProcess* s) override;
    GameState::Phase getType() override;
};

class AIPhase : public GamePhase {
public:
    void onLoad(GameProcess* s) override;
    void coordsPassed(int x, int y, GameProcess* s) override;
    void affirmationPassed(bool res, GameProcess* s) override;
    GameState::Phase getType() override;
};

class AISetUpPhase : public GamePhase {
public:
    void onLoad(GameProcess* s) override;
    void coordsPassed(int x, int y, GameProcess* s) override;
    void affirmationPassed(bool res, GameProcess* s) override;
    GameState::Phase getType() override;
};

#endif // GAMEPHASE_H
