#pragma once
#include "../Core/Stats.h"
#include "../Core/Types.h"
#include "ExpCalculator.h"
#include "Classes/ClassDefinition.h"




class Character
{
private:
    CharacterId characterId;
    ClassId classId;
    ClassDefinition classDefinition;

    std::string name;
    int experience = 0;
    int lvl = 1;
    static const int Maxlvl = 99;
    Stats stats;
    int actualHp;
    int actualMana;
    ExpTable expTable;
    void levelUp()
    {
        lvl++;

        stats = stats + classDefinition.getStatsForLevel(lvl) - classDefinition.getStatsForLevel(lvl - 1);
    }

public:
    Character(CharacterId characterId, const ClassDefinition& classDefinition, const std::string& name, const ExpTable &expTable);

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
    void lvlUpChecker();
    
};
