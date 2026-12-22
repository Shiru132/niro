#include "Characters/Character.h"
#include "Classes/ClassDefinition.h"
#include "Core/Stats.h"

#include <stdexcept>

Character::Character(CharacterId characterId, const ClassDefinition& classDefinition, const std::string& name, const ExpTable&exptable)
    : characterId(characterId), classId(classDefinition.getClassId()), classDefinition(classDefinition), name(name),
      stats(classDefinition.getStatsForLevel(1)), actualHp(stats.maxHp), actualMana(stats.maxMana), expTable(exptable)
{
    if (characterId.getCharacterId() < 0)
    {
        throw std::invalid_argument("Niepoprawne characterId");
    }
    if (classId.getClassId() < 0 || classId.getClassId() > 7)
    {
        throw std::invalid_argument("Niepoprawne classId");
    }
    if (name.empty())
    {
        throw std::invalid_argument("Pole nicku nie może być puste");
    }
    if (stats.Damage < 0 || stats.Defense < 0 || stats.maxHp < 1 || stats.maxMana < 0)
    {
        throw std::invalid_argument("Nieprawidlowe statystyki");
    }
};
void Character::lvlUpChecker(){
    
        while ((lvl < Maxlvl) && experience >= expTable.requiredExpTest()[lvl + 1])
        {
            levelUp();
        }
    }

void Character::recalculateStatsEQ(const Stats &equipmentBonus, bool resultEQ){
    if (resultEQ){
        this->stats.maxHp += equipmentBonus.maxHp;
        this->stats.Damage += equipmentBonus.Damage;
        this->stats.Defense += equipmentBonus.Defense;
        this->stats.maxMana += equipmentBonus.maxMana;
    }
    if (!resultEQ){
        this->stats.maxHp -= equipmentBonus.maxHp;
        this->stats.Damage -= equipmentBonus.Damage;
        this->stats.Defense -= equipmentBonus.Defense;
        this->stats.maxMana -= equipmentBonus.maxMana;
    }
}
void Character::takeDamage(int amount)
{
    if (amount <= 0)
        return;

    actualHp = std::max(0, actualHp - amount);
}