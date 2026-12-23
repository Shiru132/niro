#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>

#include <string_view>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class PixelFont
{
public:
    static void draw(sf::RenderTarget& target, std::string_view text,
                     sf::Vector2f position, float pixelSize, sf::Color color);
};
} // namespace Presentation
