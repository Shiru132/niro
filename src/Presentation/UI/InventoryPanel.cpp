#include "Presentation/UI/InventoryPanel.h"

#include "Presentation/UI/ItemTooltip.h"
#include "Presentation/UI/PixelFont.h"
#include "Presentation/UI/UiDrawing.h"

#include <algorithm>

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Window/Mouse.hpp>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
InventoryPanel::InventoryPanel(Character& playerCharacter, Inventory& playerInventory,
                               Equipment& playerEquipment, ItemRegistry& itemRegistry,
                               const sf::Texture& potionImage, const sf::Texture& swordImage)
    : player(playerCharacter), inventory(playerInventory), equipment(playerEquipment),
      registry(itemRegistry), potionTexture(potionImage), swordTexture(swordImage)
{
}

void InventoryPanel::draw(sf::RenderWindow& window) const
{
    drawPanel(window, {875.f, 130.f}, {385.f, 490.f});
    PixelFont::draw(window, "INVENTORY", {900.f, 154.f}, 3.f, {238, 226, 190});
    PixelFont::draw(window,
                    "SLOTS " + std::to_string(inventory.getItems().size()) + "/" +
                        std::to_string(Inventory::getInventoryMaxSize()),
                    {900.f, 186.f}, 2.f, {175, 193, 176});

    const sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
    const ItemInstance* hoveredItem = nullptr;
    float rowY = 226.f;
    if (inventory.getItems().empty())
    {
        PixelFont::draw(window, "EMPTY", {900.f, rowY}, 2.f, {210, 210, 200});
    }

    for (const auto& item : inventory.getItems())
    {
        if (!item)
        {
            continue;
        }
        if (mousePosition.x >= 900 && mousePosition.x < 1235 &&
            static_cast<float>(mousePosition.y) >= rowY &&
            static_cast<float>(mousePosition.y) < rowY + 72.f)
        {
            hoveredItem = item.get();
        }

        sf::RectangleShape row({335.f, 72.f});
        row.setPosition({900.f, rowY});
        row.setFillColor({37, 48, 48, 235});
        row.setOutlineColor({110, 125, 102, 220});
        row.setOutlineThickness(1.f);
        window.draw(row);

        const ItemDefinition& definition = registry.getItemDefiniton(item->getItemId());
        const sf::Texture* iconTexture = nullptr;
        if (item->getItemId() == ItemId(1005))
        {
            iconTexture = &potionTexture;
        }
        else if (item->getItemId() == ItemId(1007))
        {
            iconTexture = &swordTexture;
        }
        if (iconTexture != nullptr)
        {
            sf::Sprite icon(*iconTexture);
            const sf::Vector2u iconSize = iconTexture->getSize();
            const float iconScale = 48.f / static_cast<float>(std::max(iconSize.x, iconSize.y));
            icon.setScale({iconScale, iconScale});
            icon.setPosition({912.f, rowY + 10.f});
            window.draw(icon);
        }

        const std::string displayName = item->getItemId() == ItemId(1007)
            ? "MIECZ OTCHLANI"
            : definition.getName();
        PixelFont::draw(window, displayName, {974.f, rowY + 17.f}, 2.f,
                        {236, 228, 204});
        PixelFont::draw(window, "QTY " + std::to_string(item->getQuantity()),
                        {974.f, rowY + 42.f}, 2.f, {173, 194, 169});
        rowY += 82.f;
    }

    if (hoveredItem != nullptr)
    {
        drawItemTooltip(window, *hoveredItem, registry, {900.f, 405.f});
    }
    PixelFont::draw(window, "I CLOSE", {900.f, 584.f}, 2.f, {255, 218, 112});
}

std::string InventoryPanel::handleClick(sf::Vector2i position) const
{
    if (position.x < 900 || position.x >= 1235)
    {
        return {};
    }

    float rowY = 226.f;
    for (const auto& item : inventory.getItems())
    {
        if (item && position.y >= static_cast<int>(rowY) &&
            position.y < static_cast<int>(rowY + 72.f))
        {
            const ItemDefinition& definition = registry.getItemDefiniton(item->getItemId());
            if (definition.getItemType() != ItemType::Weapon)
            {
                return "ONLY WEAPONS CAN BE EQUIPPED";
            }
            for (const auto& equippedItem : equipment.getEquipment())
            {
                if (equippedItem && registry.getItemDefiniton(equippedItem->getItemId()).getItemType() ==
                                        ItemType::Weapon)
                {
                    return "WEAPON SLOT IS OCCUPIED";
                }
            }

            const InstanceId instanceId = item->getInstanceId();
            auto ownedItem = inventory.takeItem(instanceId);
            if (ownedItem && equipment.equipItem(std::move(ownedItem), registry, player))
            {
                return "ABYSS SWORD EQUIPPED";
            }
            if (ownedItem && !inventory.addItem(std::move(ownedItem), registry))
            {
                return "COULD NOT RETURN ITEM TO INVENTORY";
            }
            return "COULD NOT EQUIP WEAPON";
        }
        rowY += 82.f;
    }
    return {};
}
} // namespace Presentation
