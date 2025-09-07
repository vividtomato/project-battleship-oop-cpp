#ifndef LB3_2_GAMEMANAGER_H
#define LB3_2_GAMEMANAGER_H
#include <conio.h>
#include "GameTracker.h"
#include "TerminalOutput.h"
#include "GameProcess.h"
#include "TerminalInput.h"

template <typename Input, typename Out>
class GameManager {
public:
    GameManager(Input* i, GameTracker<Out>* o);
    ~GameManager();
    void run();
private:
    Input* in;
    GameTracker<Out>* out;
};

template <typename Input, typename Out>
GameManager<Input, Out>::GameManager(Input *i, GameTracker<Out> *o) {
    in = i;
    out = o;
}

template <typename Input, typename Out>
GameManager<Input, Out>::~GameManager() {
    delete in;
    delete out;
}

template <typename Input, typename Out>
void GameManager<Input, Out>::run() {
    int x = 0, y = 0;
    GameProcess gp;
    Command cmd;
    while(true) {
        out->update(&gp, x, y);
        cmd = in->getCommand();
        switch(cmd) {
            case Command::ANSWER_Y:
                gp.passAffirmation(true);
                break;
            case Command::ANSWER_N:
                gp.passAffirmation(false);
                break;
            case Command::UP:
                y--;
                break;
            case Command::LEFT:
                x--;
                break;
            case Command::DOWN:
                y++;
                break;
            case Command::RIGHT:
                x++;
                break;
            case Command::SELECT:
                gp.passCoords(x,y);
                break;
            case Command::LOAD:
                gp.load();
                break;
            case Command::SAVE:
                gp.save();
                break;
            case Command::QUIT:
                return;
                break;
            case Command::RESTART:
                gp.startNewGame();
                break;
        }

        x = std::max(0, x);
        x = std::min(gp.getState()->getPBoard()->getWidth()-1, x);
        y = std::max(0, y);
        y = std::min(gp.getState()->getPBoard()->getWidth()-1, y);
    }
}

#endif