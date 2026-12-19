#pragma once
#include <string>
#include <vector>
#include <memory>
#include "../Items/ItemInstance.h"
#include "Core/Types.h"


class Monster {
    private:
    MonsterId monsterId;
    std::string name;
    std::string description;
    int lvl;
    int maxHp;
    int actualHp;
    int damage;
    int defense;
    int expReward;
    int goldReward;
    
    // std::vector<std::unique_ptr<ItemInstance>>dropList;

    public:
    Monster(MonsterId monsterId,std::string name,std::string description,int lvl,int maxHp, int damage, int defense, int expReward, int goldReward);
    MonsterId getMonsterId() const { return monsterId; }
    std::string getName() const { return name; }    
    std::string getDescription() const { return description; }
    int getLvl() const { return lvl; }
    int getMaxHp() const { return maxHp; }
    int getActualHp() const { return actualHp; }
    int getDamage() const { return damage; }
    int getDefense() const { return defense; }
    int getExpReward() const { return expReward; }
    int getGoldReward() const { return goldReward; }
    
};  
