#include "Presentation/Camera/FollowCamera.h"

#include <algorithm>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
FollowCamera::FollowCamera(sf::Vector2f viewSize)
{
    view.setSize(viewSize);
    view.setCenter({viewSize.x * 0.5f, viewSize.y * 0.5f});
}

void FollowCamera::follow(sf::Vector2f target, sf::Vector2u worldSize)
{
    const sf::Vector2f viewSize = view.getSize();
    const float halfWidth = viewSize.x * 0.5f;
    const float halfHeight = viewSize.y * 0.5f;

    const float centerX = worldSize.x <= viewSize.x
        ? static_cast<float>(worldSize.x) * 0.5f
        : std::clamp(target.x, halfWidth, static_cast<float>(worldSize.x) - halfWidth);
    const float centerY = worldSize.y <= viewSize.y
        ? static_cast<float>(worldSize.y) * 0.5f
        : std::clamp(target.y, halfHeight, static_cast<float>(worldSize.y) - halfHeight);

    view.setCenter({centerX, centerY});
}
} // namespace Presentation
