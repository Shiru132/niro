
#pragma once
#include <cstddef>
#include <string>
#include <vector>
#include "Core/Types.h"


class Character;
class Monster;

class Battler{
private:


public:
    virtual int getActualHpBattler() const = 0;
    virtual void takeDamage(int amount) = 0;
    virtual int getMaxHpBattler() const = 0;
    virtual const std::string& getNameBattler() const = 0;

    virtual ~Battler() = default;
    bool isAlive() const {
    return getActualHpBattler() > 0;
    }

    bool isDead() const {
    return !isAlive();
    }
    virtual const std::vector<DetailedDropList>& getDropListFromMonsterBattler() const
    {
        static const std::vector<DetailedDropList> noDrops;
        return noDrops;
    }
    virtual int getDamageBattler() const = 0;
    virtual int getDefenseBattler() const = 0;
    virtual bool isPlayer()const =0;
    virtual int getExpRewardBattler() const { return 0; }
    virtual int getGoldRewardBattler() const { return 0; }

};

