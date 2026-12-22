#include <iostream>
#include <string>
#include <exception>

#include "Core/Types.h"
#include "Classes/ClassLoader.h"
#include "Classes/ClassRegistry.h"
#include "Characters/Character.h"
#include "Monsters/Monster.h"
#include "Combat/CombatSystem.h"

int main()
{
    try
    {
      
        ClassLoader classLoader;
        auto classes = classLoader.loadFromFile("data/Classes.json");
        ClassRegistry classRegistry(classes);

        ClassId classId(1);
        CharacterId characterId(1);

        const auto& warriorClass =
            classRegistry.getClassDefinition(classId);

        ExpTable expTable;

        Character hero(
            characterId,
            warriorClass,
            "Test Hero",
            expTable
        );

       
        MonsterId monsterId(1);

        Monster monster(
            monsterId,
            "Training Goblin",
            "Monster created for combat testing",
            1,
            100,
            15,
            5,
            10,
            5
        );

       
        CombatSystem combatSystem;

        std::cout << "===== COMBAT TEST =====\n\n";

        std::cout << hero.getNameBattler()
                  << " HP: " << hero.getActualHpBattler() << "\n";

        std::cout << monster.getNameBattler()
                  << " HP: " << monster.getActualHpBattler() << "\n";

       
        std::cout << "\n===== PLAYER ATTACK =====\n";

        int damage = combatSystem.attack(hero, monster);

        std::cout << hero.getNameBattler()
                  << " dealt " << damage << " damage!\n";

        std::cout << monster.getNameBattler()
                  << " HP: " << monster.getActualHpBattler() << "\n";

        std::cout << "\n===== MONSTER ATTACK =====\n";

        if (monster.isAlive())
        {
            int retaliation = combatSystem.attack(monster, hero);

            std::cout << monster.getNameBattler()
                      << " dealt " << retaliation << " damage!\n";
        }
        else
        {
            std::cout << "Monster is dead. Cannot attack.\n";
        }

        std::cout << hero.getNameBattler()
                  << " HP: " << hero.getActualHpBattler() << "\n";

        std::cout << "\n===== COMBAT END =====\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}