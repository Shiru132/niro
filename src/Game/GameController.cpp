#include "Game/GameController.h"
#include "Combat/Battler.h"
#include "Combat/CombatResult.h"
#include "Combat/CombatSession.h"
#include <memory>

GameController::GameController(Character &character)
    : player(character)
{
};
void GameController::applyCombatRewards(const combat::CombatResult &result){
    player.addExperience(result.experience);
    player.addGold(result.gold);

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
    if (!result.winnerName.empty() && result.isPlayer)
    {
        applyCombatRewards(result);
    }
}

