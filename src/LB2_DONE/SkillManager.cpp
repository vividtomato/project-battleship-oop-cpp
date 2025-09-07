#include "SkillManager.h"
#include "Exceptions.h"
#include <algorithm>
#include <random>

SkillManager::SkillManager(std::vector<Skill*> allSkills) {
    this->allSkills = allSkills;
}

void SkillManager::shuffle() {
    std::shuffle(allSkills.begin(), allSkills.end(), std::mt19937{std::random_device{}()});
    for (Skill* skill : allSkills) {
        this->skillQueue.push(skill);
    }
}

SkillManager::~SkillManager() {
    for (Skill* skill : allSkills) {
        delete skill;
    }
}

std::queue<Skill*>& SkillManager::getQueue() {
    return this->skillQueue;
}

std::vector<Skill*>& SkillManager::getAllSkills() {
    return this->allSkills;
}

void SkillManager::addNewSkill() {
    std::shuffle(allSkills.begin(), allSkills.end(), std::mt19937{std::random_device{}()});
    this->skillQueue.push(allSkills[0]);
}

void SkillManager::addNewSkill(int s) {
    this->skillQueue.push(allSkills[s]);
}
