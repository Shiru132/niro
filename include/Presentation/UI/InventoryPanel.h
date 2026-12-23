#pragma once

#include "Characters/Character.h"
#include "Inventory/Equipment.h"
#include "Inventory/Inventory.h"
#include "Items/ItemRegistry.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

#include <string>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class InventoryPanel
{
public:
    InventoryPanel(Character& player, Inventory& inventory, Equipment& equipment,
                   ItemRegistry& registry, const sf::Texture& potionTexture,
                   const sf::Texture& swordTexture);

    void draw(sf::RenderWindow& window) const;
    // Returns a status message when a visible inventory item was clicked.
    std::string handleClick(sf::Vector2i position) const;

private:
    Character& player;
    Inventory& inventory;
    Equipment& equipment;
    ItemRegistry& registry;
    const sf::Texture& potionTexture;
    const sf::Texture& swordTexture;
};
} // namespace Presentation
