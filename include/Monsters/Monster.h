#pragma once
#include <string>
#include <vector>
#include <memory>
#include "../Items/ItemInstance.h"
#include "Core/Types.h"

#include "Combat/Battler.h"


class Monster:public Battler {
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
    
    std::string getDescription() const { return description; }
    void takeDmgMonster(int amount){
        actualHp-=amount;
    }
    const std::string &getName()const {return name;}
    int getMaxHp() const {return maxHp;}
    int getActualHp()const{return actualHp;}
    int getLvl() const { return lvl; }
    int getDamage() const { return damage; }
    int getDefense() const { return defense; }
    int getExpReward() const { return expReward; }
    int getGoldReward() const { return goldReward; }
    //Combat Battler
    int getActualHpBattler()const override{return getActualHp();}
    void takeDamage(int amount) override;
    int getMaxHpBattler() const override {return getMaxHp();}
    const std::string& getNameBattler() const override {return getName();}
    int getDamageBattler()const override{return getDamage();}
    int getDefenseBattler()const override{return getDefense();}
    bool isPlayer()const override{return false;}
    int getExpRewardBattler() const override { return getExpReward(); }
    int getGoldRewardBattler() const override { return getGoldReward(); }
    
    
};  
