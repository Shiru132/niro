//Koordynowanie całego procesu walki
#pragma once
#include "Battler.h"
class CombatSystem{
    private:
    int characterHp;
    int characterDmg;
    int enemyHp;
    int enemyDmg;

    public:
    int showEnemyHp();
    int showCharacterHp();
    int attack(Battler &attacker, Battler &target);

};