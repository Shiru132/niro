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
namespace
{
constexpr float gridLeft = 900.f;
constexpr float gridTop = 198.f;
constexpr float cellWidth = 60.f;
constexpr float cellHeight = 48.f;
constexpr float cellGap = 6.f;
constexpr std::size_t gridColumns = 5;
constexpr std::size_t gridRows = 8;

std::optional<std::size_t> itemIndexAt(sf::Vector2i position)
{
    const float relativeX = static_cast<float>(position.x) - gridLeft;
    const float relativeY = static_cast<float>(position.y) - gridTop;
    const float cellStepX = cellWidth + cellGap;
    const float cellStepY = cellHeight + cellGap;
    if (relativeX < 0.f || relativeY < 0.f ||
        relativeX >= cellStepX * static_cast<float>(gridColumns) ||
        relativeY >= cellStepY * static_cast<float>(gridRows))
    {
        return std::nullopt;
    }

    const std::size_t column = static_cast<std::size_t>(relativeX / cellStepX);
    const std::size_t row = static_cast<std::size_t>(relativeY / cellStepY);
    if (relativeX - static_cast<float>(column) * cellStepX >= cellWidth ||
        relativeY - static_cast<float>(row) * cellStepY >= cellHeight)
    {
        return std::nullopt;
    }
    return row * gridColumns + column;
}
} // namespace

InventoryPanel::InventoryPanel(Character& playerCharacter, Inventory& playerInventory,
                               Equipment& playerEquipment, ItemRegistry& itemRegistry,
                               const sf::Texture& panelImage,
                               const std::array<sf::Texture, 33>& icons)
    : player(playerCharacter), inventory(playerInventory), equipment(playerEquipment),
      registry(itemRegistry), panelTexture(panelImage), itemTextures(icons)
{
}

void InventoryPanel::draw(sf::RenderWindow& window) const
{
    sf::Sprite panel(panelTexture);
    const sf::Vector2u panelSize = panelTexture.getSize();
    panel.setScale({385.f / static_cast<float>(panelSize.x),
                    560.f / static_cast<float>(panelSize.y)});
    panel.setPosition({875.f, 110.f});
    panel.setColor({255, 255, 255, 220});
    window.draw(panel);
    PixelFont::draw(window, "INVENTORY", {900.f, 132.f}, 3.f, {238, 226, 190});
    PixelFont::draw(window,
                    "SLOTS " + std::to_string(inventory.getItems().size()) + "/" +
                        std::to_string(Inventory::getInventoryMaxSize()),
                    {900.f, 164.f}, 2.f, {175, 193, 176});

    const sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
    const ItemInstance* hoveredItem = nullptr;
    for (std::size_t index = 0; index < gridColumns * gridRows; ++index)
    {
        const std::size_t column = index % gridColumns;
        const std::size_t row = index / gridColumns;
        const sf::Vector2f position{
            gridLeft + static_cast<float>(column) * (cellWidth + cellGap),
            gridTop + static_cast<float>(row) * (cellHeight + cellGap)};

        sf::RectangleShape cell({cellWidth, cellHeight});
        cell.setPosition(position);
        cell.setFillColor({24, 36, 34, 205});
        cell.setOutlineColor({105, 117, 91, 185});
        cell.setOutlineThickness(1.f);

        if (index >= inventory.getItems().size())
        {
            window.draw(cell);
            continue;
        }

        const auto& item = inventory.getItems()[index];
        if (!item)
        {
            window.draw(cell);
            continue;
        }
        const ItemDefinition& definition = registry.getItemDefiniton(item->getItemId());
        switch (definition.getItemType())
        {
        case ItemType::Weapon:
            cell.setOutlineColor({205, 72, 78, 230});
            break;
        case ItemType::Helmet:
        case ItemType::Shield:
        case ItemType::Armor:
            cell.setOutlineColor({199, 157, 83, 230});
            break;
        case ItemType::Potion:
            cell.setOutlineColor({85, 178, 126, 230});
            break;
        case ItemType::Neutral:
            cell.setOutlineColor({139, 113, 191, 230});
            break;
        }
        window.draw(cell);

        const int iconIndex = item->getItemId().getItemId() - 1001;
        if (iconIndex >= 0 && iconIndex < static_cast<int>(itemTextures.size()))
        {
            const sf::Texture& iconTexture = itemTextures[static_cast<std::size_t>(iconIndex)];
            sf::Sprite icon(iconTexture);
            const sf::Vector2u iconSize = iconTexture.getSize();
            const float iconScale = 36.f / static_cast<float>(std::max(iconSize.x, iconSize.y));
            icon.setScale({iconScale, iconScale});
            icon.setPosition({position.x + (cellWidth - 36.f) * 0.5f,
                              position.y + (cellHeight - 36.f) * 0.5f});
            window.draw(icon);
        }
        if (item->getQuantity() > 1)
        {
            PixelFont::draw(window, "x" + std::to_string(item->getQuantity()),
                            {position.x + 3.f, position.y + 34.f}, 1.f,
                            {255, 232, 190});
        }

        const float localX = static_cast<float>(mousePosition.x) - position.x;
        const float localY = static_cast<float>(mousePosition.y) - position.y;
        if (localX >= 0.f && localX < cellWidth && localY >= 0.f && localY < cellHeight)
        {
            hoveredItem = item.get();
        }
    }

    if (hoveredItem != nullptr)
    {
        const float tooltipY = std::clamp(static_cast<float>(mousePosition.y) - 64.f,
                                          130.f, 570.f);
        drawItemTooltip(window, *hoveredItem, registry, {520.f, tooltipY});
    }
    PixelFont::draw(window, "I CLOSE  RIGHT CLICK: DISCARD", {900.f, 638.f}, 1.5f,
                    {255, 218, 112});

    if (pendingDeleteId.has_value())
    {
        sf::RectangleShape dimmer({1280.f, 720.f});
        dimmer.setFillColor({0, 0, 0, 150});
        window.draw(dimmer);
        drawPanel(window, {440.f, 280.f}, {400.f, 160.f});
        PixelFont::draw(window, "REMOVE ITEM?", {478.f, 302.f}, 3.f,
                        {255, 222, 188});
        PixelFont::draw(window, pendingDeleteName, {478.f, 342.f}, 1.75f,
                        {225, 225, 210});
        PixelFont::draw(window, "ENTER YES  ESC NO", {478.f, 390.f}, 1.75f,
                        {255, 218, 112});
    }
}

std::string InventoryPanel::handleClick(sf::Vector2i position) const
{
    const std::optional<std::size_t> itemIndex = itemIndexAt(position);
    if (!itemIndex.has_value() || *itemIndex >= inventory.getItems().size() ||
        !inventory.getItems()[*itemIndex])
    {
        return {};
    }

    const auto& item = inventory.getItems()[*itemIndex];
    const ItemDefinition& definition = registry.getItemDefiniton(item->getItemId());
    const ItemType itemType = definition.getItemType();
    if (itemType != ItemType::Weapon && itemType != ItemType::Helmet &&
        itemType != ItemType::Shield && itemType != ItemType::Armor)
    {
        return "THIS ITEM CANNOT BE EQUIPPED";
    }

    const InstanceId instanceId = item->getInstanceId();
    auto ownedItem = inventory.takeItem(instanceId);
    if (ownedItem && equipment.equipItem(std::move(ownedItem), registry, player))
    {
        return "ITEM EQUIPPED";
    }
    if (ownedItem && !inventory.addItem(std::move(ownedItem), registry))
    {
        return "COULD NOT RETURN ITEM TO INVENTORY";
    }
    return "EQUIPMENT SLOT IS OCCUPIED";
}

bool InventoryPanel::requestDelete(sf::Vector2i position)
{
    if (pendingDeleteId.has_value())
    {
        return false;
    }
    const std::optional<std::size_t> itemIndex = itemIndexAt(position);
    if (!itemIndex.has_value() || *itemIndex >= inventory.getItems().size() ||
        !inventory.getItems()[*itemIndex])
    {
        return false;
    }

    const ItemInstance& item = *inventory.getItems()[*itemIndex];
    pendingDeleteId = item.getInstanceId();
    pendingDeleteName = registry.getItemDefiniton(item.getItemId()).getName();
    if (item.getQuantity() > 1)
    {
        pendingDeleteName += " x" + std::to_string(item.getQuantity());
    }
    return true;
}

std::string InventoryPanel::confirmDelete(bool shouldDelete)
{
    if (!pendingDeleteId.has_value())
    {
        return {};
    }

    if (!shouldDelete)
    {
        pendingDeleteId.reset();
        pendingDeleteName.clear();
        return "ITEM KEPT";
    }

    const bool removed = inventory.deleteItem(*pendingDeleteId);
    const std::string message = removed ? "REMOVED " + pendingDeleteName : "ITEM NOT FOUND";
    pendingDeleteId.reset();
    pendingDeleteName.clear();
    return message;
}
} // namespace Presentation
