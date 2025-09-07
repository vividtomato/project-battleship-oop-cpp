#include "TerminalInput.h"
#include "FileHandler.h"
#include <conio.h>
#include <set>
#include <iostream>

TerminalInput::TerminalInput(std::string filename) {
    try {
        FileHandler handler(filename, std::ios::in);
        if (!handler.getFile().is_open()) {
            setDefault();
            return;
        }

        std::string cmd;
        char key;
        std::set<char> usedKeys;
        std::set<Command> usedCommands;

        while (handler.getFile() >> cmd >> key) {
            Command command;

            if (cmd == "UP") command = Command::UP;
            else if (cmd == "DOWN") command = Command::DOWN;
            else if (cmd == "LEFT") command = Command::LEFT;
            else if (cmd == "RIGHT") command = Command::RIGHT;
            else if (cmd == "SELECT") command = Command::SELECT;
            else if (cmd == "ANSWER_Y") command = Command::ANSWER_Y;
            else if (cmd == "ANSWER_N") command = Command::ANSWER_N;
            else if (cmd == "SAVE") command = Command::SAVE;
            else if (cmd == "LOAD") command = Command::LOAD;
            else if (cmd == "RESTART") command = Command::RESTART;
            else if (cmd == "QUIT") command = Command::QUIT;
            else {
                setDefault();
                return;
            }

            if (usedKeys.find(key) != usedKeys.end() || usedCommands.find(command) != usedCommands.end()) {
                setDefault();
                return;
            }

            preset[key] = command;
            usedKeys.insert(key);
            usedCommands.insert(command);
        }

        if (preset.size() != 11) {
            setDefault();
        }

    } catch (...) {
        setDefault();
    }
}

void TerminalInput::setDefault() {
    std::cout << "Управление по умолчанию" << std::endl;
    preset.clear();
    preset['w'] = Command::UP;
    preset['a'] = Command::LEFT;
    preset['s'] = Command::DOWN;
    preset['d'] = Command::RIGHT;
    preset['x'] = Command::SELECT;
    preset['y'] = Command::ANSWER_Y;
    preset['n'] = Command::ANSWER_N;
    preset['f'] = Command::SAVE;
    preset['l'] = Command::LOAD;
    preset['r'] = Command::RESTART;
    preset['q'] = Command::QUIT;
}

Command TerminalInput::getCommand() {
    while (true) {
        char input = _getch();
        auto it = preset.find(input);
        if (it != preset.end()) {
            return it->second;
        }
    }
}