#include <iostream>
#include <string>
#include <exception>

#include "Core/Types.h"
#include "Classes/ClassLoader.h"
#include "Classes/ClassRegistry.h"
#include "Characters/Character.h"
#include "Monsters/Monster.h"
#include "Combat/CombatSession.h"

//Test

void runCombat(const std::string& title, Battler& first, Battler& second)
{
    std::cout << "\n====================================\n";
    std::cout << title << "\n";
    std::cout << "====================================\n";

    CombatSession session(first, second);

    session.start();

    int turn = 0;
    constexpr int MAX_TURNS = 1000;

    while (
        session.getState() == CombatState::FirstBattlerTurn ||
        session.getState() == CombatState::SecondBattlerTurn
    )
    {
        bool firstTurn =
            session.getState() == CombatState::FirstBattlerTurn;

        Battler& attacker = firstTurn ? first : second;
        Battler& target = firstTurn ? second : first;

        int hpBefore = target.getActualHpBattler();

        std::cout << "\n[" << ++turn << "] "
                  << attacker.getNameBattler()
                  << " attacks "
                  << target.getNameBattler() << '\n';

        session.performTurn();

        int damage = hpBefore - target.getActualHpBattler();

        std::cout << "Damage dealt: " << damage << '\n';

        std::cout << first.getNameBattler()
                  << " HP: " << first.getActualHpBattler() << '\n';

        std::cout << second.getNameBattler()
                  << " HP: " << second.getActualHpBattler() << '\n';

        if (turn >= MAX_TURNS)
        {
            std::cout << "Combat exceeded turn limit!\n";
            return;
        }
    }

    auto result = session.getResult();

    std::cout << "\n========== COMBAT RESULT ==========\n";

    if (result.winnerName.empty())
    {
        std::cout << "Combat did not produce a result.\n";
        return;
    }

    std::cout << "Winner: " << result.winnerName << '\n';
    std::cout << "Gold reward: " << result.gold << '\n';
    std::cout << "Experience reward: " << result.experience << '\n';

    std::cout << "===================================\n";
}

int main()
{
    try
    {
        // Load classes
        ClassLoader classLoader;
        auto classes = classLoader.loadFromFile("data/Classes.json");
        ClassRegistry classRegistry(classes);

        ExpTable expTable;

        ClassId classId(1);
        const auto& warriorClass =
            classRegistry.getClassDefinition(classId);

        // PvM Character
        Character hero(
            CharacterId(1),
            warriorClass,
            "Test Hero",
            expTable
        );

        // PvM Monster
        Monster goblin(
            MonsterId(1),
            "Training Goblin",
            "Monster created for combat testing",
            1,
            30,
            8,
            5,
            120,
            60
        );

        // PvP Characters
        Character playerOne(
            CharacterId(2),
            warriorClass,
            "Player One",
            expTable
        );

        Character playerTwo(
            CharacterId(3),
            warriorClass,
            "Player Two",
            expTable
        );

        // PvM
        runCombat("PVM TEST", hero, goblin);

        // PvP
        runCombat("PVP TEST", playerOne, playerTwo);
    }
    catch (const std::exception& e)
    {
        std::cerr << "ERROR: " << e.what() << '\n';
        return 1;
    }

    return 0;
}