#include "Characters/Character.h"
#include "Classes/ClassLoader.h"
#include "Classes/ClassRegistry.h"
#include "Core/IdGenerator.h"
#include "Game/GameController.h"
#include "Inventory/Equipment.h"
#include "Inventory/Inventory.h"
#include "Items/ItemLoader.h"
#include "Items/ItemRegistry.h"
#include "Monsters/Monster.h"
#include "Monsters/MonsterLoader.h"
#include "Monsters/MonsterRegistry.h"
#include "Presentation/GameApp.h"

#include <exception>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace
{
std::filesystem::path projectRoot()
{
#ifdef NIRO_PROJECT_ROOT
    return std::filesystem::path(NIRO_PROJECT_ROOT);
#else
    std::filesystem::path candidate = std::filesystem::current_path();
    while (!candidate.empty())
    {
        if (std::filesystem::exists(candidate / "data" / "Classes.json"))
        {
            return candidate;
        }
        const auto parent = candidate.parent_path();
        if (parent == candidate)
        {
            break;
        }
        candidate = parent;
    }
    throw std::runtime_error("Could not find the NIRO project root.");
#endif
}
} // namespace

int main()
{
    try
    {
        const std::filesystem::path root = projectRoot();

        ClassLoader classLoader;
        const auto classes = classLoader.loadFromFile((root / "data" / "Classes.json").string());
        ClassRegistry classRegistry(classes);
        const ClassDefinition& warrior = classRegistry.getClassDefinition(ClassId(1));

        MonsterLoader monsterLoader;
        const auto monsters = monsterLoader.loadFromFile((root / "data" / "Monsters.json").string());
        MonsterRegistry monsterRegistry(monsters);
        const Monster& goblinTemplate = monsterRegistry.getMonster(MonsterId(2001));

        ExpTable experienceTable;
        Character player(CharacterId(1), warrior, "Forest Scout", experienceTable);
        // The registry holds templates; this mutable copy is the live encounter.
        Monster goblin(goblinTemplate.getMonsterId(), goblinTemplate.getName(),
                       goblinTemplate.getDescription(), goblinTemplate.getLvl(),
                       goblinTemplate.getMaxHp(), goblinTemplate.getDamage(),
                       goblinTemplate.getDefense(), goblinTemplate.getExpReward(),
                       goblinTemplate.getGoldReward());

        ItemLoader itemLoader;
        const auto itemDefinitions = itemLoader.loadFromFile((root / "data" / "Items.json").string());
        ItemRegistry itemRegistry(itemDefinitions);
        Inventory inventory;
        auto potion = std::make_unique<ItemInstance>(
            InstanceId(IdGenerator::getInstance().generateInstanceId()), ItemId(1005), 0, 0, 3);
        if (!inventory.addItem(std::move(potion), itemRegistry))
        {
            throw std::runtime_error("Could not add the starting potion to Inventory.");
        }
        auto abyssSword = std::make_unique<ItemInstance>(
            InstanceId(IdGenerator::getInstance().generateInstanceId()), ItemId(1007), 0, 0, 1);
        if (!inventory.addItem(std::move(abyssSword), itemRegistry))
        {
            throw std::runtime_error("Could not add the Abyss Sword to Inventory.");
        }
        Equipment equipment;

        GameController gameController(player);
        Presentation::GameApp game(root / "Assets", player, goblin,
                                   gameController, inventory, equipment, itemRegistry);
        return game.run();
    }
    catch (const std::exception& exception)
    {
        std::cerr << "NIRO presentation error: " << exception.what() << '\n';
        return 1;
    }
}
