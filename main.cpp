

// #include <iostream>
// #include <memory>
// #include <vector>
// #include <algorithm>

// #include "include/Character.h"
// #include "include/Monster.h"
// #include "include/MonsterDatabase.h"
// #include "include/Warrior.h"
// #include "include/Mage.h"
// #include "include/Archer.h"
// #include "Monsters/CombatEngine.h"
// #include "include/Items.h"
// #include "include/Inventory.h"

// int main()
// {
//     MonsterDatabase database;
//     Monster &monster = database.getMonster(0);
//     std::unique_ptr<Character> hero = nullptr;
//     ItemsList itemslist;

//     Item &item = itemslist.getItem(2);
//     Item &item1 = itemslist.getItem(1);
//     Item &item2 = itemslist.getItem(0);
//     Item &item3 = itemslist.getItem(2);
//     Item &item4 = itemslist.getItem(2);
//        Inventory inventory;
//        inventory.addItem(item,-2);
//        inventory.addItem(item1,2);
//        inventory.addItem(item2,0);
//        inventory.addItem(item3,-3);
//        inventory.addItem(item4,3);

//     inventory.checkInventory();

//     // todo ekwipunek i dokończenie itemów
//     CreateHero(hero);
//     GameMenu(hero.get(), monster);
// }

#include "Core/IdGenerator.h"
#include "Items/ItemDefinition.h"
#include "Items/ItemInstance.h"
#include "Core/Types.h"
#include "Items/ItemLoader.h"
#include "Items/ItemRegistry.h"
#include <string>
#include "Inventory/Inventory.h"
#include "Classes/ClassDefinition.h"
#include "Classes/ClassLoader.h"
#include "Classes/ClassRegistry.h"
// #include "Characters/Character.h"
// #include "Monsters/Monster.h"
// #include "Monsters/MonsterLoader.h"
// #include "Monsters/MonsterRegistry.h" 

#include <iostream>


int main()
{
    std::string path = "data/items.json";
    ItemLoader itemloader;
    auto items = itemloader.loadFromFile(path);
    ItemRegistry itemRegistry(items);
    ItemId itemid(1001);
    ItemId itemid2(1001);
    ItemId itemid3(1002);
    ItemId itemid4(9999);
    IdGenerator &generator = IdGenerator::getInstance();
    InstanceId instanceId(generator.generateInstanceId());
    Inventory inventory;

    const auto &it = itemRegistry.getItemDefiniton(itemid);
    const auto &it2 = itemRegistry.getItemDefiniton(itemid2);
    const auto &it3 = itemRegistry.getItemDefiniton(itemid3);

    std::cout << it.getName() << std::endl;
    std::cout << it2.getName() << std::endl;
    std::cout << it3.getName() << std::endl;

    auto itemInstance = std::make_unique<ItemInstance>(instanceId, itemid2, 2, 20, 1);
    inventory.addItem(std::move(itemInstance), itemRegistry);

    std::string pathClasses = "data/Classes.json";
    ClassLoader classLoader;
    auto classes = classLoader.loadFromFile(pathClasses);
    ClassRegistry classRegistry(classes);
    ClassId classid(1);
    ClassId classid2(2);
    ClassId classid3(3);
 

    const auto &warriorClass = classRegistry.getClassDefinition(classid);
    Stats statsLevel10 = warriorClass.getStatsForLevel(10);
    std::cout << "basehp: " << warriorClass.getBaseStats().maxHp << std::endl;
    std::cout << "classId: " << warriorClass.getClassId().getClassId() << std::endl;
    std::cout << "descript: " << warriorClass.getDescription() << std::endl;
    std::cout << "name: " << warriorClass.getName() << std::endl;
    std::cout << "statgrowth: " << warriorClass.getStatGrowth().maxHp << std::endl;
    std::cout << "Staty na wyzszym lvlu: "<< statsLevel10.maxHp<<std::endl;
   

    return 0;
}
