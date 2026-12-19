#include "Inventory/Inventory.h"

#include "Core/IdGenerator.h"
#include "Core/Types.h"
#include "Items/ItemDefinition.h"
#include "Items/ItemInstance.h"
#include "Items/ItemLoader.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>


TEST(InventoryTest, TakeItemTest)
{
    std::string path = "data/Items.json";
    ItemLoader itemLoader;
    auto items = itemLoader.loadFromFile(path);
    ItemRegistry itemRegistry(items);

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
    auto takenItem = inventory.takeItem(instanceId2);

    ASSERT_NE(takenItem, nullptr);
    EXPECT_EQ(takenItem->getInstanceId(), instanceId2);
    EXPECT_EQ(takenItem->getQuantity(), 1);
    EXPECT_EQ(inventory.getItems().size(), 1);
}
TEST(InvnetoryTest, DeleteItemTest)
{
    std::string path = "data/Items.json";
    ItemLoader itemLoader;
    auto items = itemLoader.loadFromFile(path);
    ItemRegistry itemRegistry(items);

    Inventory inventory;
    IdGenerator& generator = IdGenerator::getInstance();
    InstanceId instanceId(generator.generateInstanceId());
    ItemId itemId(1001);
    InstanceId instanceId2(generator.generateInstanceId());
    ItemId itemId2(1002);

    auto itemInstance = std::make_unique<ItemInstance>(instanceId, itemId, 2, 20, 1);
    inventory.addItem(std::move(itemInstance), itemRegistry);
    EXPECT_EQ(inventory.deleteItem(instanceId), true);
    EXPECT_NE(inventory.deleteItem(instanceId2), true);
}
TEST(InvnetoryTest, InventoryOverflow)
{
    std::string path = "data/Items.json";
    ItemLoader itemLoader;
    auto items = itemLoader.loadFromFile(path);
    ItemRegistry itemRegistry(items);

    Inventory inventory;
    IdGenerator& generator = IdGenerator::getInstance();
    InstanceId instanceId(generator.generateInstanceId());
    ItemId itemId(1005);

    ItemId itemId2(1002);

    auto itemInstance = std::make_unique<ItemInstance>(instanceId, itemId, 0, 0, 1000);

    ASSERT_THROW(inventory.addItem(std::move(itemInstance), itemRegistry);, std::invalid_argument);
}
