#include "GameState.h"
#include <iostream>
#include <cstdint>
#include <sstream>
#include "Exceptions.h"

GameState::GameState(Board* playerB, Board* aiB, ShipManager* playerMan, ShipManager* aiMan, FlagRegister* flagReg) {
    playerBoard = playerB;
    aiBoard = aiB;
    playerManager = playerMan;
    aiManager = aiMan;
    flags = flagReg;
    io = new KeyboardInputOutputManager();
    setUpSkillManager();
    skillManager->shuffle();
}

void GameState::delAll() {
    delete playerBoard;
    delete aiBoard;
    delete flags;
    delete skillManager;
    delete playerManager;
    delete aiManager;
}

GameState::~GameState() {
    delAll();
    delete io;
}

Board* GameState::getPBoard() {
    return playerBoard;
}

Board* GameState::getAIBoard() {
    return aiBoard;
}

ShipManager* GameState::getPManager() {
    return playerManager;
}

ShipManager* GameState::getAIManager() {
    return aiManager;
}

SkillManager* GameState::getSkillManager() {
    return skillManager;
}

FlagRegister* GameState::getFlagRegister() {
    return flags;
}

GameState::Phase GameState::getPhase() {
    return curPhase;
}

void GameState::setPBoard(Board* b) {
    playerBoard = b;
}

void GameState::setAIBoard(Board* b) {
    aiBoard = b;
}

void GameState::setPManager(ShipManager* m) {
    playerManager = m;
}

void GameState::setAIManager(ShipManager* m) {
    aiManager = m;
}

void GameState::setUpSkillManager() {

    skillManager = new SkillManager({
                                        new DoubleDamageSkill(flags, io),
                                        new ScanSkill(aiBoard, io),
                                        new RandomSegmentSkill(aiBoard, io)
                                    });
}

void GameState::setFlagRegister(FlagRegister* f) {
    flags = f;
}

void GameState::setPhase(GameState::Phase newPhase) {
    curPhase = newPhase;
}

bool noShipOrOutOfB(Board* b, int x, int y) {
    if (x < 0 || y < 0 || x >= b->getWidth() || y >= b->getWidth())
        return true;
    else
        return b->getCell(x,y).getStatus() == Cell::Status::empty;
}

void outShips(std::ostream &buffer, ShipManager* m, Board* b) {
    std::vector<Ship*> ships_lin;
    for (const auto& row : m->getShipList()) {
        for (Ship* element : row) {
            ships_lin.push_back(element);
        }
    }
    buffer << ships_lin.size() << " " << b->getShipCount() << " ";
    for (int x = 0; x < b->getWidth(); x++) {
        for (int y = 0; y < b->getWidth(); y++) {
            if (!noShipOrOutOfB(b, x, y)
                && noShipOrOutOfB(b, x, y-1)
                && noShipOrOutOfB(b, x-1, y)) {
                buffer << b->getCell(x,y).getShip().getLength() << " ";
                buffer << x << " " << y << " " << (b->getCell(x,y).getShip().getOrientation() == Ship::Orientation::horizontal) << " ";
                for (int z = 0; z < b->getCell(x,y).getShip().getLength(); z++) {
                    buffer << (int) b->getCell(x,y).getShip().getSegmentState(z) << " ";
                }

            }
        }
    }
    for (int x = b->getShipCount(); x < ships_lin.size(); x++) {
        buffer << ships_lin[x]->getLength() << " ";
        for (int z = 0; z < ships_lin[x]->getLength(); z++) {
            buffer << (int) ships_lin[x]->getSegmentState(z) << " ";
        }
    }
    std::vector<std::pair<int,int>> known;
    for (int x = 0; x < b->getWidth(); x++) {
        for (int y = 0; y < b->getWidth(); y++) {
            if(!b->getCell(x,y).isUnknownCell()) {
                known.push_back(std::make_pair(x,y));
            }
        }
    }

    buffer << known.size() << " ";

    for (int x = 0; x < known.size(); x++) {
        buffer << known[x].first << " " << known[x].second << " ";
    }
}

unsigned int saveHash(const std::string& data) { //Хэш итоговой строки
    unsigned int base = 16777619;        // Простое число
    unsigned int start = 21661261;   // Начальное значение
    unsigned int hash = start;
    for (unsigned char c : data) {
        hash ^= c;                  // XOR с байтом данных
        hash *= base;          // Умножение на константу
    }
    return hash;
}


std::ostream& operator<<(std::ostream& os, GameState& state) {
    std::ostringstream buffer; // Временный поток для формирования строки
    buffer << state.getPBoard()->getWidth() << " ";
    outShips(buffer, state.getPManager(), state.getPBoard());
    outShips(buffer, state.getAIManager(), state.getAIBoard());
    std::queue<Skill*> q (state.getSkillManager()->getQueue());
    buffer << state.getFlagRegister()->getFlag() << " " << (int)state.getPhase() << " ";
    buffer << q.size() << " ";
    while (!q.empty()) {
        buffer << (int)q.front()->getType() << " ";
        q.pop();
    }
    std::string data = buffer.str();            // Получаем строку из временного потока
    unsigned int hash = saveHash(data);        // Вычисляем хэш строки
    os << hash << " " << data;                         // Пишем хэш и данные в итоговый поток
    return os;
}

std::vector<Ship*> inShips(std::istream& is, Board* b) {
    std::vector<Ship*> allShips;
    int placed, total;
    is >> total >> placed;
    if (total < 1 || placed < 0 || placed > total) {
        throw CorruptedSave();
    }
    for (int x = 0; x < placed; x++) {
        int len, x0, y0, orient;
        is >> len >> x0 >> y0 >> orient;
        if (total < 1 || placed < 0 || placed > total) {
            throw CorruptedSave();
        }
        Ship* cur = new Ship(len);
        for (int y = 0; y < len; y++) {
            int tmp;
            is >> tmp;
            cur->setSegmentState(y, (Ship::State) tmp);
        }
        cur->setOrientation(orient == 1 ? Ship::Orientation::horizontal : Ship::Orientation::vertical);
        b->placeShip(*cur, x0, y0);
        allShips.push_back(cur);
    }
    for (int x = placed; x < total; x++) {
        int len;
        is >> len;
        Ship* cur = new Ship(len);
        for (int y = 0; y < len; y++) {
            int tmp;
            is >> tmp;
            cur->setSegmentState(y, (Ship::State) tmp);
        }
        allShips.push_back(cur);
    }

    int knownS;
    is >> knownS;
    for (int x = 0; x < knownS; x++) {
        int x0, y0;
        is >> x0 >> y0;
        b->getCell(x0,y0).setKnown();
    }

    return allShips;

}

std::istream& operator>>(std::istream& is, GameState& state) {
    unsigned int savedHash; // Хэш из файла
    is >> savedHash;        // Считываем хэш

    // Буфер для временного хранения всех данных файла
    std::ostringstream buffer;
    is.get();
    buffer << is.rdbuf(); // Считываем всё содержимое потока (кроме хэша)

    // Вычисляем хэш считанных данных
    std::string data = buffer.str();
    if (data.empty()) {
        throw CorruptedSave();
    }
    if (data[data.size() - 1] == '\n') {
        data.pop_back();
    }
    unsigned int calculatedHash = saveHash(data);
    if (savedHash != calculatedHash) {
        throw CorruptedSave(); // Если хэш не совпадает
    }
    std::istringstream dataStream(data); // Поток для чтения данных из строки
    int w;
    dataStream >> w;
    if (w < 0) {
        throw CorruptedSave();
    }
    while (!state.getSkillManager()->getQueue().empty()) {
        state.getSkillManager()->getQueue().pop();
    }
    state.delAll();
    state.setPBoard(new Board(w));
    state.setAIBoard(new Board(w));

    try {
        std::vector<Ship*> ps = inShips(dataStream, state.getPBoard());
        std::vector<Ship*> as = inShips(dataStream, state.getAIBoard());
        state.setPManager(new ShipManager(ps));
        state.setAIManager(new ShipManager(as));
    } catch (CorruptedSave&) {
        throw CorruptedSave();
    }

    int flag, phase;
    dataStream >> flag >> phase;
    if (flag != 0 && flag != 1) {
        throw CorruptedSave();
    }
    if (phase < 0 || (int)phase > 4) {
        throw CorruptedSave();
    }

    state.setFlagRegister(new FlagRegister());
    state.getFlagRegister()->setFlag(flag);
    state.setPhase((GameState::Phase)phase);
    state.setUpSkillManager();

    int skillSize, curSkill;
    dataStream >> skillSize;
    if (skillSize < 0) {
        throw CorruptedSave();
    }

    for (int x = 0; x < skillSize; x++) {
        dataStream >> curSkill;
        if (curSkill < 0 || curSkill > 2) {
            throw CorruptedSave();
        }
        for (int y = 0; y < state.getSkillManager()->getAllSkills().size(); y++) {
            if ((int)(state.getSkillManager()->getAllSkills()[y])->getType() == curSkill) {
                state.getSkillManager()->addNewSkill(y);
            }
        }
    }

    return is;
}