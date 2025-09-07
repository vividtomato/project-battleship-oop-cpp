#include "GamePhase.h"
#include "LB2_DONE/Exceptions.h"
#include <queue>
#include <windows.h>
#include <iostream>

void PlayerSetUpPhase::affirmationPassed(bool res, GameProcess* s) {
    if (x < 0 || y < 0) {
        return;
    }
    try {
        ships[curShip]->setOrientation(res ? Ship::Orientation::vertical : Ship::Orientation::horizontal);
        s->getState()->getPBoard()->placeShip(*ships[curShip], x, y);
        curShip++;
        if (ships.size() == curShip) {
            s->changePhase(new AISetUpPhase());
        }
    }
    catch (NoSpaceException &e) {
        std::cout << "Занято! Невозможно поставить";
        Sleep(1000);
    }
    catch (OutsideBoardException &e) {
        std::cout << "Корабль вне границ! Невозможно поставить";
        Sleep(1000);
    }
}

void PlayerSetUpPhase::coordsPassed(int x, int y, GameProcess* s) {
    this->x = x;
    this->y = y;
}
void PlayerSetUpPhase::onLoad(GameProcess* s) {
    for (const auto& row : s->getState()->getPManager()->getShipList()) {
        for (Ship* element : row) {
            ships.push_back(element);
        }
    }
    curShip = s->getState()->getPBoard()->getShipCount();
}
GameState::Phase PlayerSetUpPhase::getType() {
    return GameState::Phase::playerSetUp;
}


void PlayerAttackPhase::affirmationPassed(bool res, GameProcess* s) {
    return;
}
void PlayerAttackPhase::coordsPassed(int x, int y, GameProcess* s) {
    s->getState()->getAIBoard()->attack(x,y);
    if (s->getState()->getFlagRegister()->getFlag() == 2) {
        s->getState()->getAIBoard()->attack(x,y);
        s->getState()->getFlagRegister()->setFlag(0);
    }

    s->changePhase(new AIPhase());
}
void PlayerAttackPhase::onLoad(GameProcess* s) {
    return;
}
GameState::Phase PlayerAttackPhase::getType() {
    return GameState::Phase::playerAttack;
}


void PlayerSkillPhase::affirmationPassed(bool res, GameProcess* s) {
    if (res) {
        std::queue<Skill*>& q = s->getState()->getSkillManager()->getQueue();
        Skill* sk = q.front();
        std::string applied = (int)sk->getType() == 0? " двойной урон" : (int)sk->getType() == 1? " сканер" : " удар в случайную клетку";
        std::cout << "Применён" << applied << std::endl;
        bool r = sk->apply();
        if (r) {
            q.pop();
            s->changePhase(new PlayerAttackPhase());
            Sleep(1000);
        }
        else {
            return;
        }
    }
    else {
        s->changePhase(new PlayerAttackPhase());
    }
}
void PlayerSkillPhase::coordsPassed(int x, int y, GameProcess* s) {
    return;
}
void PlayerSkillPhase::onLoad(GameProcess* s) {
    if (s->getState()->getSkillManager()->getQueue().empty()){
        s->changePhase(new PlayerAttackPhase());
    }
}
GameState::Phase PlayerSkillPhase::getType() {
    return GameState::Phase::playerSkill;
}

void AIPhase::affirmationPassed(bool res, GameProcess* s) {
    return;
}
void AIPhase::coordsPassed(int x, int y, GameProcess* s) {
    return;
}
void AIPhase::onLoad(GameProcess* s) {
    for (int x = 0; x < s->getSettings()->getBoardSize(); x++) {
        for (int y = 0; y < s->getSettings()->getBoardSize(); y++) {
            if(s->getState()->getPBoard()->getCell(x,y).getStatus() == Cell::Status::ship) {
                Cell& cell = s->getState()->getPBoard()->getCell(x,y);
                if(cell.getShip().getSegmentState(cell.getSegmentIndex()) != Ship::State::destroyed) {
                    s->getState()->getPBoard()->attack(x,y);
                    s->changePhase(new PlayerSkillPhase());
                    return;
                }
            }
        }
    }
    s->changePhase(new PlayerSkillPhase());
}
GameState::Phase AIPhase::getType() {
    return GameState::Phase::aiTurn;
}

void AISetUpPhase::affirmationPassed(bool res, GameProcess* s) {
    return;
}
void AISetUpPhase::coordsPassed(int x, int y, GameProcess* s) {
    return;
}
void AISetUpPhase::onLoad(GameProcess* s) {
    int x = 0;
    int y = 0;
    for (const auto& row : s->getState()->getAIManager()->getShipList()) {
        for (Ship* element : row) {
            if (x + element->getLength() >= s->getSettings()->getBoardSize()) {
                y += 2;
                x = 0;
            }
            element->setOrientation(Ship::Orientation::horizontal);
            s->getState()->getAIBoard()->placeShip(*element, x, y);
            x += element->getLength() + 1;
        }
    }
    s->changePhase(new PlayerSkillPhase());
}
GameState::Phase AISetUpPhase::getType() {
    return GameState::Phase::aiSetUp;
}
