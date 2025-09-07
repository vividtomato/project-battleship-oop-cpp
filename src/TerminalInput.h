#ifndef TERMINAL_H
#define TERMINAL_H
#include <string>
#include <map>

enum class Command {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    SELECT,
    ANSWER_Y,
    ANSWER_N,
    SAVE,
    LOAD,
    RESTART,
    QUIT
};

class TerminalInput {
public:
    TerminalInput(std::string filename);
    void setDefault();
    Command getCommand();

private:
    std::map<char, Command> preset;
};
#endif
