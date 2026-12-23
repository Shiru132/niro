#include "Presentation/World/ForestMap.h"
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
bool ForestMap::canMoveTo(sf::Vector2f center, float radius) const
{
    const sf::Vector2u size = getSize();
    if (center.x - radius < 0.f || center.y - radius < 0.f ||
        center.x + radius > static_cast<float>(size.x) ||
        center.y + radius > static_cast<float>(size.y))
    {
        return false;
    }

    for (const Obstacle& obstacle : obstacles)
    {
        const bool overlaps =
            center.x + radius > obstacle.left &&
            center.x - radius < obstacle.left + obstacle.width &&
            center.y + radius > obstacle.top &&
            center.y - radius < obstacle.top + obstacle.height;
        if (overlaps)
        {
            return false;
        }
    }

    return true;
}
} // namespace Presentation
