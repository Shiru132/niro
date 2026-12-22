#include "Combat/CombatSystem.h"
#include <algorithm>

int CombatSystem::attack(Battler &attacker, Battler &target){
    if(attacker.isAlive()&&target.isAlive()){
    int finalDmg = std::max(1,attacker.getDamageBattler()-target.getDefenseBattler());
   
    
        target.takeDamage(finalDmg);
        return finalDmg;
    }
    return 0;
}