#include "Combat/CombatSession.h"

#include "Combat/CombatResult.h"
#include "Core/IRandom.h"

CombatSession::CombatSession(Battler& first, Battler& second) : firstBattler(first), secondBattler(second)
{
}

CombatState CombatSession::getState() const
{
    return state;
}
void CombatSession::start()
{
    if (firstBattler.isPlayer() && secondBattler.isPlayer())
    {
        pvp = true;
    }
    if (firstBattler.isAlive() && secondBattler.isAlive() && (state == CombatState::NotStarted))
    {
        state = CombatState::FirstBattlerTurn;
    }
};
void CombatSession::performTurn()
{
    switch (state)
    {
    case CombatState::NotStarted:
        break;

    case CombatState::FirstBattlerTurn:
        combatSystem.attack(firstBattler, secondBattler);

        if (secondBattler.isAlive())
        {
            state = CombatState::SecondBattlerTurn;
        }
        else
        {
            state = CombatState::FirstBattlerWon;
            break;
        }
        break;

    case CombatState::SecondBattlerTurn:
        combatSystem.attack(secondBattler, firstBattler);
        if (firstBattler.isAlive())
        {
            state = CombatState::FirstBattlerTurn;
        }
        else
        {
            state = CombatState::SecondBattlerWon;
            break;
        }
        break;

    case CombatState::FirstBattlerWon:
        break;

    case CombatState::SecondBattlerWon:
        break;
    }
}
combat::CombatResult CombatSession::getResult()
{
    Battler* winnerBattler = nullptr;
    Battler* loserBattler = nullptr;

    switch (state)
    {
    case CombatState::FirstBattlerWon:
        winnerBattler = &firstBattler;
        loserBattler = &secondBattler;
        break;
    case CombatState::SecondBattlerWon:
        winnerBattler = &secondBattler;
        loserBattler = &firstBattler;
        break;
    case CombatState::NotStarted:
    case CombatState::FirstBattlerTurn:
    case CombatState::SecondBattlerTurn:
        return battleResult = {};
    }
    std::vector<ItemId> dropped;
    if (!pvp && !loserBattler->isPlayer())
    {
        dropped = DropperFromMobs(loserBattler->getDropListFromMonsterBattler())
                      .value_or(std::vector<ItemId>{});
    }
    battleResult = {
        winnerBattler->getNameBattler(),
        pvp ? 0 : loserBattler->getGoldRewardBattler(),
        pvp ? 0 : loserBattler->getExpRewardBattler(),
        winnerBattler->isPlayer(),
        pvp,
        dropped,
    };
    return battleResult;
};
