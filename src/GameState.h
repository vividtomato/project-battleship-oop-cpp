#ifndef GAMESTATE_H
#define GAMESTATE_H
#include "LB1_DONE/Board.h"
#include "LB1_DONE/ShipManager.h"
#include "LB2_DONE/SkillManager.h"
#include "LB2_DONE/FlagRegister.h"

class GameState {
public:
    enum class Phase {playerSetUp, aiSetUp, playerSkill, playerAttack, aiTurn};
    GameState(Board* playerB, Board* aiB, ShipManager* playerMan, ShipManager* aiMan, FlagRegister* flagReg);
    ~GameState();

    Board* getPBoard();
    Board* getAIBoard();
    ShipManager* getPManager();
    ShipManager* getAIManager();
    SkillManager* getSkillManager();
    FlagRegister* getFlagRegister();
    Phase getPhase();

    void delAll();

    void setPBoard(Board* b);
    void setAIBoard(Board* b);
    void setPManager(ShipManager* m);
    void setAIManager(ShipManager* m);
    void setUpSkillManager();
    void setFlagRegister(FlagRegister* f);
    void setPhase(Phase newPhase);

private:
    Board* playerBoard;
    Board* aiBoard;
    ShipManager* playerManager;
    ShipManager* aiManager;
    SkillManager* skillManager;
    FlagRegister* flags;
    InputOutputManager* io;
    Phase curPhase = Phase::playerSetUp;
};

std::ostream& operator << (std::ostream &os, GameState &state);
std::istream& operator >> (std::istream &is, GameState &state);

#endif // GAMESTATE_H
