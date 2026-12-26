#pragma once

#include "Characters/Character.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class CharacterStatsPanel
{
public:
    CharacterStatsPanel(const Character& player, const sf::Texture& panelTexture);
    void draw(sf::RenderWindow& window) const;

private:
    const Character& player;
    const sf::Texture& panelTexture;
};
} // namespace Presentation
