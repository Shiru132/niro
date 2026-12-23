#pragma once

#include "Items/ItemInstance.h"
#include "Items/ItemRegistry.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/
namespace Presentation
{
void drawItemTooltip(sf::RenderWindow& window, const ItemInstance& item,
                     const ItemRegistry& registry, sf::Vector2f position);
} // namespace Presentation
