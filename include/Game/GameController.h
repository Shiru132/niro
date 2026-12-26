#pragma once
#include "Characters/Character.h"
#include "Combat/Battler.h"
#include "Combat/CombatResult.h"
#include "Combat/CombatSession.h"
#include "Combat/CombatSystem.h"
#include "Inventory/Inventory.h"
#include "Items/ItemRegistry.h"
#include "Monsters/Monster.h"

#include <memory>

class GameController
{
private:
    Character& player;
    Inventory& inventory;
    const ItemRegistry& itemRegistry;
    std::unique_ptr<CombatSession> activeCombat;

    void applyCombatRewards(const combat::CombatResult& result);

public:
    GameController(Character& player, Inventory& inventory, const ItemRegistry& itemRegistry);
    void startCombat(Battler& enemy, CombatState state);
    void performCombatTurn(CombatSession& combatSession);
};
