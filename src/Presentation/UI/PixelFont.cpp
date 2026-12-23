#include "Presentation/UI/PixelFont.h"

#include <array>
#include <cctype>
#include <cstdint>
#include <unordered_map>

#include <SFML/Graphics/RectangleShape.hpp>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
namespace
{
using Glyph = std::array<std::uint8_t, 7>;

const std::unordered_map<char, Glyph>& glyphs()
{
    static const std::unordered_map<char, Glyph> table{
        {'A', {14, 17, 17, 31, 17, 17, 17}}, {'B', {30, 17, 17, 30, 17, 17, 30}},
        {'C', {14, 17, 16, 16, 16, 17, 14}}, {'D', {30, 17, 17, 17, 17, 17, 30}},
        {'E', {31, 16, 16, 30, 16, 16, 31}}, {'F', {31, 16, 16, 30, 16, 16, 16}},
        {'G', {14, 17, 16, 23, 17, 17, 15}}, {'H', {17, 17, 17, 31, 17, 17, 17}},
        {'I', {14, 4, 4, 4, 4, 4, 14}}, {'J', {7, 2, 2, 2, 18, 18, 12}},
        {'K', {17, 18, 20, 24, 20, 18, 17}}, {'L', {16, 16, 16, 16, 16, 16, 31}},
        {'M', {17, 27, 21, 21, 17, 17, 17}}, {'N', {17, 25, 21, 19, 17, 17, 17}},
        {'O', {14, 17, 17, 17, 17, 17, 14}}, {'P', {30, 17, 17, 30, 16, 16, 16}},
        {'Q', {14, 17, 17, 17, 21, 18, 13}}, {'R', {30, 17, 17, 30, 20, 18, 17}},
        {'S', {15, 16, 16, 14, 1, 1, 30}}, {'T', {31, 4, 4, 4, 4, 4, 4}},
        {'U', {17, 17, 17, 17, 17, 17, 14}}, {'V', {17, 17, 17, 17, 17, 10, 4}},
        {'W', {17, 17, 17, 21, 21, 21, 10}}, {'X', {17, 17, 10, 4, 10, 17, 17}},
        {'Y', {17, 17, 10, 4, 4, 4, 4}}, {'Z', {31, 1, 2, 4, 8, 16, 31}},
        {'0', {14, 17, 19, 21, 25, 17, 14}}, {'1', {4, 12, 4, 4, 4, 4, 14}},
        {'2', {14, 17, 1, 2, 4, 8, 31}}, {'3', {30, 1, 1, 14, 1, 1, 30}},
        {'4', {2, 6, 10, 18, 31, 2, 2}}, {'5', {31, 16, 16, 30, 1, 1, 30}},
        {'6', {14, 16, 16, 30, 17, 17, 14}}, {'7', {31, 1, 2, 4, 8, 8, 8}},
        {'8', {14, 17, 17, 14, 17, 17, 14}}, {'9', {14, 17, 17, 15, 1, 1, 14}},
        {':', {0, 4, 4, 0, 4, 4, 0}}, {'/', {1, 1, 2, 4, 8, 16, 16}},
        {'-', {0, 0, 0, 31, 0, 0, 0}}, {'+', {0, 4, 4, 31, 4, 4, 0}},
        {'.', {0, 0, 0, 0, 0, 12, 12}}, {'!', {4, 4, 4, 4, 4, 0, 4}},
    };
    return table;
}
} // namespace

void PixelFont::draw(sf::RenderTarget& target, std::string_view text,
                     sf::Vector2f position, float pixelSize, sf::Color color)
{
    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);
    float cursorX = position.x;

    for (char rawCharacter : text)
    {
        const char character = static_cast<char>(std::toupper(static_cast<unsigned char>(rawCharacter)));
        const auto found = glyphs().find(character);
        if (found != glyphs().end())
        {
            for (std::size_t row = 0; row < found->second.size(); ++row)
            {
                for (std::size_t column = 0; column < 5; ++column)
                {
                    const auto bit = static_cast<std::uint8_t>(1u << (4u - column));
                    if ((found->second[row] & bit) != 0)
                    {
                        pixel.setPosition({cursorX + static_cast<float>(column) * pixelSize,
                                           position.y + static_cast<float>(row) * pixelSize});
                        target.draw(pixel);
                    }
                }
            }
        }
        cursorX += pixelSize * (character == ' ' ? 4.f : 6.f);
    }
}
} // namespace Presentation
