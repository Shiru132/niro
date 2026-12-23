#pragma once

#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class FollowCamera
{
public:
    explicit FollowCamera(sf::Vector2f viewSize);

    void follow(sf::Vector2f target, sf::Vector2u worldSize);
    const sf::View& getView() const { return view; }

private:
    sf::View view;
};
} // namespace Presentation
