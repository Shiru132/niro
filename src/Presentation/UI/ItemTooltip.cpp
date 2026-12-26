#include "Presentation/UI/ItemTooltip.h"

#include "Presentation/UI/PixelFont.h"

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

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
const char* itemTypeName(ItemType itemType)
{
    switch (itemType)
    {
    case ItemType::Weapon: return "WEAPON";
    case ItemType::Helmet: return "HELMET";
    case ItemType::Shield: return "SHIELD";
    case ItemType::Armor: return "ARMOR";
    case ItemType::Potion: return "POTION";
    case ItemType::Neutral: return "MISC";
    }
    return "ITEM";
}

std::vector<std::string> wrapWords(const std::string& text, std::size_t maxCharacters)
{
    std::istringstream stream(text);
    std::vector<std::string> lines;
    std::string word;
    std::string line;
    while (stream >> word)
    {
        if (!line.empty() && line.size() + 1 + word.size() > maxCharacters)
        {
            lines.push_back(line);
            line.clear();
        }
        if (!line.empty())
        {
            line += ' ';
        }
        line += word;
    }
    if (!line.empty())
    {
        lines.push_back(line);
    }
    return lines;
}
} // namespace

void drawItemTooltip(sf::RenderWindow& window, const ItemInstance& item,
                     const ItemRegistry& registry, sf::Vector2f position)
{
    sf::RectangleShape tooltip({315.f, 150.f});
    tooltip.setPosition(position);
    tooltip.setFillColor({14, 18, 24, 245});
    tooltip.setOutlineColor({205, 72, 78, 240});
    tooltip.setOutlineThickness(2.f);
    window.draw(tooltip);

    const ItemDefinition& definition = registry.getItemDefiniton(item.getItemId());
    const std::string name = item.getItemId() == ItemId(1007)
        ? "MIECZ OTCHLANI"
        : definition.getName();
    PixelFont::draw(window, name, {position.x + 12.f, position.y + 10.f}, 2.f,
                    {255, 226, 196});
    PixelFont::draw(window,
                    std::string(itemTypeName(definition.getItemType())) + "  VALUE " +
                        std::to_string(definition.getValue()) + " GOLD",
                    {position.x + 12.f, position.y + 32.f}, 1.25f,
                    {255, 218, 112});

    const std::vector<std::string> lines = wrapWords(definition.getDescription(), 32);
    float lineY = position.y + 52.f;
    for (std::size_t index = 0; index < std::min<std::size_t>(lines.size(), 3); ++index)
    {
        PixelFont::draw(window, lines[index], {position.x + 12.f, lineY}, 1.5f,
                        {205, 205, 200});
        lineY += 14.f;
    }

    const std::string stats = "DMG +" +
        std::to_string(definition.getDamage() + item.getBonusDamage()) +
        " DEF +" + std::to_string(definition.getDefense()) +
        " HP +" + std::to_string(definition.getHp());
    PixelFont::draw(window, stats, {position.x + 12.f, position.y + 124.f}, 1.25f,
                    {255, 105, 105});
}
} // namespace Presentation
