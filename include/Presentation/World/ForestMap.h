#pragma once

#include <array>

#include <SFML/System/Vector2.hpp>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class ForestMap
{
public:
    sf::Vector2u getSize() const { return {1280, 1280}; }
    bool canMoveTo(sf::Vector2f center, float radius) const;

private:
    struct Obstacle
    {
        float left;
        float top;
        float width;
        float height;
    };

    const std::array<Obstacle, 8> obstacles{{
        {285.f, 15.f, 155.f, 155.f},
        {470.f, 0.f, 210.f, 180.f},
        {1035.f, 0.f, 245.f, 175.f},
        {385.f, 185.f, 175.f, 125.f},
        {930.f, 185.f, 230.f, 240.f},
        {0.f, 1040.f, 215.f, 240.f},
        {1060.f, 1040.f, 220.f, 240.f},
        {1035.f, 620.f, 175.f, 115.f},
    }};
};
} // namespace Presentation
