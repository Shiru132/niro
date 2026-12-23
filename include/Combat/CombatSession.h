#pragma once
#include "Battler.h"
#include "CombatSystem.h"
#include "CombatResult.h"


enum class CombatState {
    NotStarted,
    FirstBattlerTurn,
    SecondBattlerTurn,
    FirstBattlerWon,
    SecondBattlerWon
};

class CombatSession{
    private:
    Battler& firstBattler;
    Battler & secondBattler;
    CombatSystem combatSystem;
    CombatState state = CombatState::NotStarted;
    combat::CombatResult battleResult;
    bool pvp = false;

    public:
    CombatSession(Battler &attacker, Battler &targer);
    void start();
    void performTurn();
    CombatState getState() const;
    combat::CombatResult getResult();

};

