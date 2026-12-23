#pragma once
#include "Characters/Character.h"
#include "Combat/Battler.h"
#include "Monsters/Monster.h"
#include "Combat/CombatSession.h"
#include "Combat/CombatSystem.h"
#include "Combat/CombatResult.h"
#include <memory>
class GameController{
    private:
    Character &player;
    std::unique_ptr<CombatSession> activeCombat;
  
    void applyCombatRewards(const combat::CombatResult&result);
    public:
    GameController(Character &player);
    void startCombat(Battler &enemy,CombatState state);
    void performCombatTurn(CombatSession &combatSession);
   

};