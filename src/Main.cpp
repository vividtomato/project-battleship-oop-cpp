#include <iostream>
#include "TerminalInput.h"
#include "TerminalOutput.h"
#include "GameTracker.h"

#include "GameManager.h"

int main(){
    system("chcp 65001");

    GameManager<TerminalInput, TerminalOutput> man(new TerminalInput("ctrl.txt"),
                                                   new GameTracker<TerminalOutput>(new TerminalOutput()));
    man.run();


    return 0;
}
