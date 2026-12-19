#include "Inventory/Equipment.h"

#include "Characters/Character.h"
#include "Core/IdGenerator.h"
#include "Core/Types.h"
#include "Inventory/Inventory.h"
#include "Items/ItemDefinition.h"
#include "Items/ItemInstance.h"
#include "Items/ItemLoader.h"

#include <gtest/gtest.h>

TEST(EquipmentTest, EquipmentStatsTest)
{
    // arrange
    ExpTable expTable;
    CharacterId characterId{1};
    ClassId classId{1};
    const std::string name{"Testowa"};
    const Stats baseStats{100, 50, 20, 10};
    const Stats statGrowth{10, 5, 4, 2};
    const ClassDefinition classDefinition{classId, "Warrior", "A test class.", baseStats, statGrowth};
    std::string path = "data/Items.json";
    ItemLoader itemLoader;
    auto items = itemLoader.loadFromFile(path);
    ItemRegistry itemRegistry(items);
    Character character(characterId, classDefinition, name,expTable);

    Inventory inventory;
    IdGenerator& generator = IdGenerator::getInstance();
    InstanceId instanceId(generator.generateInstanceId());
    ItemId itemId(1001);
    InstanceId instanceId2(generator.generateInstanceId());
    ItemId itemId2(1002);

    auto itemInstance = std::make_unique<ItemInstance>(instanceId, itemId, 2, 20, 1);
    inventory.addItem(std::move(itemInstance), itemRegistry);
    auto itemInstance2 = std::make_unique<ItemInstance>(instanceId2, itemId2, 2, 20, 1);
    inventory.addItem(std::move(itemInstance2), itemRegistry);
  
    Equipment equipment;
    auto it =EquipmentSlot::Weapon;
    equipment.equipItem(inventory.takeItem(instanceId), itemRegistry, character);
    ASSERT_EQ(character.getStats().maxHp, 100);
    ASSERT_EQ(character.getStats().Damage, 55);
    equipment.unequipItem(it, inventory, itemRegistry, character);
    ASSERT_EQ(character.getStats().Damage, 20);
};
