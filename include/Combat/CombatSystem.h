//Koordynowanie całego procesu walki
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
    void BattleTurn();
    
    int attack(Battler &attacker, Battler &target);

};