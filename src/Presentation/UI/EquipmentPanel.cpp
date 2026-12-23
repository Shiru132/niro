#include "Presentation/UI/EquipmentPanel.h"

#include "Presentation/UI/ItemTooltip.h"
#include "Presentation/UI/PixelFont.h"

#include <algorithm>
#include <array>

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
struct SlotView
{
    EquipmentSlot slot;
    ItemType type;
    const char* label;
    sf::Vector2f position;
};

constexpr std::array<SlotView, 4> slots{{
    {EquipmentSlot::Weapon, ItemType::Weapon, "WEAPON", {58.f, 228.f}},
    {EquipmentSlot::Helmet, ItemType::Helmet, "HELMET", {204.f, 228.f}},
    {EquipmentSlot::Shield, ItemType::Shield, "SHIELD", {58.f, 350.f}},
    {EquipmentSlot::Armor, ItemType::Armor, "ARMOR", {204.f, 350.f}},
}};
} // namespace

EquipmentPanel::EquipmentPanel(Character& playerCharacter, Inventory& playerInventory,
                               Equipment& playerEquipment, ItemRegistry& itemRegistry,
                               const sf::Texture& equipmentPanelTexture,
                               const sf::Texture& swordImage)
    : player(playerCharacter), inventory(playerInventory), equipment(playerEquipment),
      registry(itemRegistry), panelTexture(equipmentPanelTexture), swordTexture(swordImage)
{
}

void EquipmentPanel::draw(sf::RenderWindow& window) const
{
    sf::Sprite panel(panelTexture);
    const sf::Vector2u panelSize = panelTexture.getSize();
    panel.setScale({350.f / static_cast<float>(panelSize.x),
                    480.f / static_cast<float>(panelSize.y)});
    panel.setPosition({18.f, 140.f});
    window.draw(panel);

    PixelFont::draw(window, "EQUIPMENT", {58.f, 164.f}, 3.f, {238, 226, 190});
    PixelFont::draw(window, "ATK " + std::to_string(player.getStats().Damage),
                    {58.f, 195.f}, 2.f, {255, 218, 112});

    const sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
    const ItemInstance* hoveredItem = nullptr;
    for (const SlotView& slot : slots)
    {
        const bool hovered = mousePosition.x >= static_cast<int>(slot.position.x) &&
            mousePosition.x < static_cast<int>(slot.position.x + 105.f) &&
            mousePosition.y >= static_cast<int>(slot.position.y) &&
            mousePosition.y < static_cast<int>(slot.position.y + 100.f);

        sf::RectangleShape slotShape({105.f, 100.f});
        slotShape.setPosition(slot.position);
        slotShape.setFillColor({22, 23, 29, 235});
        slotShape.setOutlineColor(hovered ? sf::Color(235, 65, 72) : sf::Color(165, 157, 145));
        slotShape.setOutlineThickness(hovered ? 2.f : 1.f);
        window.draw(slotShape);
        PixelFont::draw(window, slot.label,
                        {slot.position.x + 10.f, slot.position.y + 8.f}, 1.5f,
                        {210, 205, 194});

        const ItemInstance* item = findEquipped(slot.type);
        if (item != nullptr)
        {
            if (item->getItemId() == ItemId(1007))
            {
                sf::Sprite sword(swordTexture);
                const sf::Vector2u iconSize = swordTexture.getSize();
                const float scale = 56.f / static_cast<float>(std::max(iconSize.x, iconSize.y));
                sword.setScale({scale, scale});
                sword.setPosition({slot.position.x + 25.f, slot.position.y + 34.f});
                window.draw(sword);
            }
            else
            {
                PixelFont::draw(window, "EQUIPPED",
                                {slot.position.x + 10.f, slot.position.y + 55.f}, 1.5f,
                                {190, 210, 180});
            }
            if (hovered)
            {
                hoveredItem = item;
            }
        }
        else
        {
            PixelFont::draw(window, "EMPTY",
                            {slot.position.x + 22.f, slot.position.y + 58.f}, 1.5f,
                            {130, 132, 135});
        }
    }

    PixelFont::draw(window, "CLICK WEAPON TO UNEQUIP", {43.f, 470.f}, 1.5f,
                    {222, 190, 180});
    PixelFont::draw(window, "C CLOSE", {58.f, 592.f}, 2.f, {255, 218, 112});
    if (hoveredItem != nullptr)
    {
        drawItemTooltip(window, *hoveredItem, registry, {375.f, 490.f});
    }
}

std::string EquipmentPanel::handleClick(sf::Vector2i position) const
{
    const bool clickedWeaponSlot = position.x >= 58 && position.x < 163 &&
        position.y >= 228 && position.y < 328;
    if (!clickedWeaponSlot)
    {
        return {};
    }
    if (findEquipped(ItemType::Weapon) == nullptr)
    {
        return "WEAPON SLOT IS EMPTY";
    }

    EquipmentSlot slot = EquipmentSlot::Weapon;
    if (equipment.unequipItem(slot, inventory, registry, player))
    {
        return "WEAPON UNEQUIPPED";
    }
    return "INVENTORY CANNOT HOLD ITEM";
}

const ItemInstance* EquipmentPanel::findEquipped(ItemType itemType) const
{
    for (const auto& item : equipment.getEquipment())
    {
        if (item && registry.getItemDefiniton(item->getItemId()).getItemType() == itemType)
        {
            return item.get();
        }
    }
    return nullptr;
}
} // namespace Presentation
