#ifndef LB3_2_GAMETRACKER_H
#define LB3_2_GAMETRACKER_H
#include "GameProcess.h"
#include <string>
#include <vector>

template<typename Render>
class GameTracker {
public:
    GameTracker(Render* r);
    ~GameTracker();
    void update(GameProcess* g, int x, int y);
private:
    Render* render;
};

template<typename Render>
GameTracker<Render>::GameTracker(Render *r) {
    render = r;
}

template<typename Render>
GameTracker<Render>::~GameTracker() {
    delete render;
}


template<typename Render>
void GameTracker<Render>::update(GameProcess *g, int x, int y) {
    std::vector<std::string> info;
    switch (g->getState()->getPhase()) {
        case GameState::Phase::playerSetUp:
            info.emplace_back("Расстановка кораблей");
            info.emplace_back("Выбор координаты с помощью X, затем Y/N для вертикального/горизонтального поворота");
            break;
        case GameState::Phase::playerSkill:
            info.emplace_back("Время использовать навык");
            info.emplace_back("Нажмите Y, чтобы использовать, иначе N");
            break;
        case GameState::Phase::playerAttack:
            info.emplace_back("Ход для атаки");
            info.emplace_back("Используйте X для выбора клетки");
            break;
    }
    if (g->getState()->getSkillManager()->getQueue().empty()) {
        info.emplace_back("Навыков нет");
    }
    else {
        switch (g->getState()->getSkillManager()->getQueue().front()->getType()) {
            case Skills::Scan:
                info.emplace_back("Следующий навык: Сканер");
                break;
            case Skills::DD:
                info.emplace_back("Cледующий навык: Двойной урон");
                break;
            case Skills::RandomShot:
                info.emplace_back("Cледующий навык: Случайный сегмент");
                break;
        }
    }
    info.emplace_back("Выбрана клетка " + std::to_string(x) + ":" +std::to_string(y));
    render->draw(*g->getState()->getPBoard(), *g->getState()->getAIBoard(), info);
}

#endif
