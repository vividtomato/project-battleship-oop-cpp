cmake_minimum_required(VERSION 3.20)
project(LB4)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories(LB1_DONE)
include_directories(LB2_DONE)

add_executable(LB4
        LB1_DONE/Board.cpp
        LB1_DONE/Board.h
        LB1_DONE/Cell.cpp
        LB1_DONE/Cell.h
        LB1_DONE/Ship.cpp
        LB1_DONE/Ship.h
        LB1_DONE/ShipManager.cpp
        LB1_DONE/ShipManager.h
        LB2_DONE/Exceptions.cpp
        LB2_DONE/Exceptions.h
        LB2_DONE/FlagRegister.cpp
        LB2_DONE/FlagRegister.h
        LB2_DONE/InputOutputManager.cpp
        LB2_DONE/InputOutputManager.h
        LB2_DONE/Skill.cpp
        LB2_DONE/Skill.h
        LB2_DONE/SkillManager.cpp
        LB2_DONE/SkillManager.h
        FileHandler.cpp
        FileHandler.h
        GamePhase.cpp
        GamePhase.h
        GameProcess.cpp
        GameProcess.h
        GameSettings.cpp
        GameSettings.h
        GameState.cpp
        GameState.h
        TerminalInput.cpp
        TerminalInput.h
        TerminalOutput.cpp
        TerminalOutput.h
        GameTracker.h
        Main.cpp GameManager.h
        FileHandler.cpp)
