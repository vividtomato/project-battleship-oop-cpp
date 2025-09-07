#ifndef SKILL_H
#define SKILL_H
#include "../LB1_DONE/Board.h"
#include "InputOutputManager.h"
#include "FlagRegister.h"


enum class Skills {DD, Scan, RandomShot};

class Skill{
public:
    virtual ~Skill()=default;
    virtual bool apply() = 0;
    virtual Skills getType() = 0;
};


class DoubleDamageSkill: public Skill {
public:
    DoubleDamageSkill(FlagRegister* flagRegister, InputOutputManager* inputOutputManager);
    bool apply() override;
    Skills getType() override;
private:
    FlagRegister* flagRegister;
    InputOutputManager* inputOutputManager;
};

class ScanSkill: public Skill {
public:
    ScanSkill(Board* opponentBoard, InputOutputManager* inputOutputManager);
    bool apply() override;
    Skills getType() override;
private:
    Board* opponentBoard;
    InputOutputManager* inputOutputManager;
};

class RandomSegmentSkill: public Skill {
public:
    RandomSegmentSkill(Board* opponentBoard, InputOutputManager* inputOutputManager);
    bool apply() override;
    Skills getType() override;
private:
    Board* opponentBoard;
    InputOutputManager* inputOutputManager;
};

#endif
