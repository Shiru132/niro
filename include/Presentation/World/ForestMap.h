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
    sf::Vector2u getSize() const { return {1920, 1280}; }
    bool canMoveTo(sf::Vector2f center, float radius) const;

private:
    struct Obstacle
    {
        float left;
        float top;
        float width;
        float height;
    };

    const std::array<Obstacle, 10> obstacles{{
        {0.f, 0.f, 185.f, 305.f},
        {350.f, 0.f, 210.f, 205.f},
        {820.f, 0.f, 255.f, 165.f},
        {1660.f, 0.f, 260.f, 245.f},
        {0.f, 390.f, 155.f, 450.f},
        {0.f, 1015.f, 285.f, 265.f},
        {1630.f, 1000.f, 290.f, 280.f},
        {1770.f, 330.f, 150.f, 420.f},
        {1310.f, 1040.f, 235.f, 240.f},
        {455.f, 1095.f, 180.f, 185.f},
    }};
};
} // namespace Presentation
