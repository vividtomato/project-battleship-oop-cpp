#ifndef SKILLMANAGER_H
#define SKILLMANAGER_H
#include <queue>
#include "Skill.h"
#include "InputOutputManager.h"
#include "FlagRegister.h"

class SkillManager {
public:
    SkillManager(std::vector<Skill*> allSkills);
    ~SkillManager();
    void shuffle();
    void addNewSkill();
    void addNewSkill(int s);
    std::queue<Skill*>& getQueue();
    std::vector<Skill*>& getAllSkills();

private:
    std::queue<Skill*> skillQueue;
    std::vector<Skill*> allSkills;
};

#endif
