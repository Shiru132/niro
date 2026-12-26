#pragma once

#include "Characters/Character.h"
#include "Inventory/Equipment.h"
#include "Inventory/Inventory.h"
#include "Items/ItemRegistry.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

#include <array>
#include <string>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class EquipmentPanel
{
public:
    EquipmentPanel(Character& player, Inventory& inventory, Equipment& equipment,
                   ItemRegistry& registry, const sf::Texture& panelTexture,
                   const std::array<sf::Texture, 33>& itemTextures);

    void draw(sf::RenderWindow& window) const;
    // Returns a status message when the weapon slot was clicked.
    std::string handleClick(sf::Vector2i position) const;

private:
    const ItemInstance* findEquipped(ItemType itemType) const;

    Character& player;
    Inventory& inventory;
    Equipment& equipment;
    ItemRegistry& registry;
    const sf::Texture& panelTexture;
    const std::array<sf::Texture, 33>& itemTextures;
};
} // namespace Presentation
