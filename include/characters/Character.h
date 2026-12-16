#pragma once
#include "../core/Stats.h"
#include "../core/Types.h"
#include "classes/ClassDefinition.h"
#include "ExpCalculator.h"

class Character
{
private:
    CharacterId characterId;
    ClassId classId;
    ClassDefinition classDefinition;
    std::string path = "data/Experience.json";
    ExperienceChecker experienceChecker;
    std::map<int, int> requiredExp = experienceChecker.loadFromFileExp(path);

    std::string name;
    int experience = 0;
    int lvl = 1;
    static const int Maxlvl = 99;
    Stats stats;
    int actualHp;
    int actualMana;
    void levelUp()
    {
        lvl++;
        //do poprawy bo nadpisuje po lvlu staty z eq
        stats = classDefinition.getStatsForLevel(lvl);
    }

public:
    Character(CharacterId characterId, const ClassDefinition& classDefinition, const std::string& name);

    // void checkIfMaxHp()
    // {
    //     if (actualHp > stats.maxHp)
    //     {
    //         actualHp == stats.maxHp;
    //     }
    // }
    void recalculateStatsEQ(const Stats& equipmentBonus, bool resultEQ);
    CharacterId getCharacterId() const
    {
        return characterId;
    }
    ClassId getClassId() const
    {
        return classId;
    }
    const std::string& getName() const
    {
        return name;
    }
    int getLvl() const
    {
        return lvl;
    }
    const Stats& getStats() const
    {
        return stats;
    }
    int getActualHp() const
    {
        return actualHp;
    }
    int getActualMana() const
    {
        return actualMana;
    }
    int getExperience() const
    {
        return experience;
    }
    void addExperience(int experience)
    {
        if (experience < 0)
        {
            return;
        }
        this->experience += experience;
        lvlUpChecker();
    }
    void lvlUpChecker()
    {
        while ((lvl < Maxlvl) && experience >= requiredExp[lvl + 1])
        {
            levelUp();
        }
    }
};
