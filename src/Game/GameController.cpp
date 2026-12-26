#include "Game/GameController.h"
#include "Combat/Battler.h"
#include "Combat/CombatResult.h"
#include "Combat/CombatSession.h"
#include "Inventory/Inventory.h"
#include "Items/ItemInstance.h"
#include "Core/IdGenerator.h"
#include <memory>

GameController::GameController(Character& character, Inventory& playerInventory,
                               const ItemRegistry& registry)
    : player(character), inventory(playerInventory), itemRegistry(registry)
{
}

void GameController::applyCombatRewards(const combat::CombatResult& result)
{
    player.addExperience(result.experience);
    player.addGold(result.gold);

    for (const ItemId droppedItemId : result.dropped)
    {
        auto drop = std::make_unique<ItemInstance>(
            InstanceId(IdGenerator::getInstance().generateInstanceId()), droppedItemId, 0, 0, 1);
        inventory.addItem(std::move(drop), itemRegistry);
    }
}

void GameController::performCombatTurn(CombatSession& combatSession)
{
    combatSession.performTurn();
}

void GameController::startCombat(Battler& enemy, CombatState state)
{
    if (!player.isAlive() || !enemy.isAlive() ||
        state != CombatState::NotStarted)
    {
        return;
    }

    CombatSession combatSession(player, enemy);
    combatSession.start();

    while (player.isAlive() && enemy.isAlive())
    {
        performCombatTurn(combatSession);
    }

    const auto result = combatSession.getResult();
    if (!result.winnerName.empty() && result.isPlayer && !result.isPvp)
    {
        applyCombatRewards(result);
    }
}

