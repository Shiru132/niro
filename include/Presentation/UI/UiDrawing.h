#pragma once

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/
namespace Presentation
{
inline void drawPanel(sf::RenderWindow& window, sf::Vector2f position, sf::Vector2f size)
{
    sf::RectangleShape panel(size);
    panel.setPosition(position);
    panel.setFillColor({15, 24, 28, 225});
    panel.setOutlineColor({185, 164, 112, 220});
    panel.setOutlineThickness(2.f);
    window.draw(panel);
}
} // namespace Presentation
