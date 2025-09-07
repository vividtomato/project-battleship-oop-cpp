#include "GameProcess.h"
#include "LB2_DONE/Skill.h"
#include "FileHandler.h"
#include "Exceptions.h"
#include <iostream>
#include <windows.h>

GameProcess::GameProcess() {
    settings = new GameSettings();
    ShipManager* managerP = new ShipManager(settings->getShipAmount());
    ShipManager* managerA = new ShipManager(settings->getShipAmount());
    Board* boardP = new Board(settings->getBoardSize());
    Board* boardA = new Board(settings->getBoardSize());
    FlagRegister* flags = new FlagRegister();

    state = new GameState(boardP, boardA, managerP, managerA, flags);
    phase = new PlayerSetUpPhase();
    phase->onLoad(this);
}

GameProcess::~GameProcess() {
    delete settings;
    delete state;
    delete phase;
}

void GameProcess::passCoords(int x, int y) {
    phase->coordsPassed(x,y,this);
}
void GameProcess::passAffirmation(bool p) {
    phase->affirmationPassed(p, this);
}

GameSettings* GameProcess::getSettings(){
    return settings;
}

GameState* GameProcess::getState() {
    return state;
}

GamePhase* GameProcess::getPhase() {
    return phase;
}


void GameProcess::changePhase(GamePhase* n) {
    if (state->getPManager()->countDead() == state->getPManager()->getSize()) {
        startNewGame();
        return;
    }
    if (state->getAIManager()->countDead() == state->getAIManager()->getSize()) {
        delete state->getAIManager();
        delete state->getAIBoard();
        state->setAIManager(new ShipManager(settings->getShipAmount()));
        state->setAIBoard(new Board(settings->getBoardSize()));
        changePhase(new AISetUpPhase());
        return;
    }
    for(int x = prevDead; x < state->getAIManager()->countDead(); x++) {
        state->getSkillManager()->addNewSkill();
    }
    prevDead = state->getAIManager()->countDead();
    delete phase;
    phase = n;
    state->setPhase(n->getType());
    phase->onLoad(this);
}
void GameProcess::save() {
    try {
        FileHandler f("save.txt", std::ios::out);
        f.writeGameState(*state);
    }
    catch (std::runtime_error& e) {
        std::cout << "Что-то пошло не так при попытке записи :(" << std::endl;
    }
}

void GameProcess::load() {
    try {
        FileHandler f("save.txt", std::ios::in);
        f.readGameState(*state);
        switch (state->getPhase()) {
            case GameState::Phase::playerSkill:
                changePhase(new PlayerSkillPhase());
                break;
            case GameState::Phase::playerSetUp:
                changePhase(new PlayerSetUpPhase());
                break;
            case GameState::Phase::playerAttack:
                changePhase(new PlayerAttackPhase());
                break;
        }
    }
    catch (std::runtime_error& e) {
        std::cout << e.what() << std::endl;
        Sleep(1000);
    }
    catch(CorruptedSave& e){
        std::cout << "У вас битый файл сохранения! :(" << std::endl;
        std::cout << "Возвращение к предыдущей игре" << std::endl;
        switch (state->getPhase()) {
            case GameState::Phase::playerSkill:
                changePhase(new PlayerSkillPhase());
                break;
            case GameState::Phase::playerSetUp:
                changePhase(new PlayerSetUpPhase());
                break;
            case GameState::Phase::playerAttack:
                changePhase(new PlayerAttackPhase());
                break;
        }
        Sleep(1000);
    }
}

void GameProcess::startNewGame() {
    delete settings;
    delete state;
    delete phase;

    settings = new GameSettings();
    ShipManager *managerP = new ShipManager(settings->getShipAmount());
    ShipManager *managerA = new ShipManager(settings->getShipAmount());
    Board *boardP = new Board(settings->getBoardSize());
    Board *boardA = new Board(settings->getBoardSize());
    FlagRegister *flags = new FlagRegister();

    state = new GameState(boardP, boardA, managerP, managerA, flags);
    phase = new PlayerSetUpPhase();
    phase->onLoad(this);

}

