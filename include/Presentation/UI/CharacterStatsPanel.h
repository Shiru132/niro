#pragma once

#include "Characters/Character.h"

#include <SFML/Graphics/RenderWindow.hpp>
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
    explicit CharacterStatsPanel(const Character& player);
    void draw(sf::RenderWindow& window) const;

private:
    const Character& player;
};
} // namespace Presentation
