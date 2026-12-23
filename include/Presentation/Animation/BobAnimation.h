#pragma once

#include <cmath>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class BobAnimation
{
public:
    float offset(float seconds, bool moving) const
    {
        const float amplitude = moving ? 4.f : 1.5f;
        const float frequency = moving ? 14.f : 2.5f;
        return std::sin(seconds * frequency) * amplitude;
    }
};
} // namespace Presentation
