#pragma once
#include "Core/Stats.h"
#include "Core/Types.h"
#include "Classes/ClassDefinition.h"
#include "ExpCalculator.h"


#include "Combat/Battler.h"





class Character : public Battler
{
private:
    CharacterId characterId;
    ClassId classId;
    ClassDefinition classDefinition;
    int gold =0;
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
    void takeDMG(int amount){
        actualHp-=amount;
    }
    
    CharacterId getCharacterId() const {return characterId;}
    ClassId getClassId() const{return classId;}
    const std::string& getName() const {return name;}
    int getActualHp()const {return actualHp;}
    int getMaxHp() const {return stats.maxHp;}
    int getLvl() const{return lvl;}
    const Stats& getStats() const{return stats;}
    
    int getActualMana() const{return actualMana;}
    int getExperience() const{return experience;}
    void addExperience(int experience)
    {
        if (experience < 0)
        {
            return;
        }
        this->experience += experience;
        lvlUpChecker();
    }
    void addGold(int gold)
    {
        if (gold < 0)
        {
            return;
        }
        this->gold += gold;
        lvlUpChecker();
    }
    void lvlUpChecker();

    //combat battler
    int getActualHpBattler()const override{return getActualHp();}
    void takeDamage(int amount) override;
    int getMaxHpBattler() const override {return getMaxHp();}
    const std::string& getNameBattler() const override {return getName();}
    int getDamageBattler()const override{return stats.Damage;}
    int getDefenseBattler()const override{return stats.Defense;}
    bool isPlayer()const override{return true;}
};


