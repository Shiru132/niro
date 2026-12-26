#pragma once

#include "Characters/Character.h"
#include "Inventory/Equipment.h"
#include "Inventory/Inventory.h"
#include "Items/ItemRegistry.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

#include <array>
#include <optional>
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
                   ItemRegistry& registry, const sf::Texture& panelTexture,
                   const std::array<sf::Texture, 33>& itemTextures);

    void draw(sf::RenderWindow& window) const;
    // Returns a status message when a visible inventory item was clicked.
    std::string handleClick(sf::Vector2i position) const;
    bool requestDelete(sf::Vector2i position);
    bool hasPendingDelete() const { return pendingDeleteId.has_value(); }
    std::string confirmDelete(bool shouldDelete);

private:
    Character& player;
    Inventory& inventory;
    Equipment& equipment;
    ItemRegistry& registry;
    const sf::Texture& panelTexture;
    const std::array<sf::Texture, 33>& itemTextures;
    std::optional<InstanceId> pendingDeleteId;
    std::string pendingDeleteName;
};
} // namespace Presentation
