#include "Presentation/UI/CharacterStatsPanel.h"

#include "Presentation/UI/PixelFont.h"
#include "Presentation/UI/UiDrawing.h"

#include <string>

#include <SFML/Graphics/Sprite.hpp>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
CharacterStatsPanel::CharacterStatsPanel(const Character& playerCharacter,
                                         const sf::Texture& equipmentPanelTexture)
    : player(playerCharacter), panelTexture(equipmentPanelTexture)
{
}

void CharacterStatsPanel::draw(sf::RenderWindow& window) const
{
    const Stats& stats = player.getStats();
    sf::Sprite panel(panelTexture);
    const sf::Vector2u panelSize = panelTexture.getSize();
    panel.setScale({420.f / static_cast<float>(panelSize.x),
                    395.f / static_cast<float>(panelSize.y)});
    panel.setPosition({430.f, 145.f});
    window.draw(panel);
    PixelFont::draw(window, "CHARACTER STATS", {458.f, 170.f}, 3.f,
                    {238, 226, 190});
    PixelFont::draw(window, player.getName(), {458.f, 207.f}, 2.f,
                    {175, 193, 176});

    PixelFont::draw(window, "LEVEL       " + std::to_string(player.getLvl()),
                    {458.f, 252.f}, 2.f, {255, 218, 112});
    PixelFont::draw(window, "EXP         " + std::to_string(player.getExperience()),
                    {458.f, 288.f}, 2.f, {238, 226, 190});
    PixelFont::draw(window, "HP          " + std::to_string(player.getActualHp()) +
                        " / " + std::to_string(player.getMaxHp()),
                    {458.f, 324.f}, 2.f, {100, 220, 125});
    PixelFont::draw(window, "MANA        " + std::to_string(player.getActualMana()) +
                        " / " + std::to_string(stats.maxMana),
                    {458.f, 360.f}, 2.f, {105, 175, 255});
    PixelFont::draw(window, "DAMAGE      " + std::to_string(stats.Damage),
                    {458.f, 396.f}, 2.f, {255, 125, 110});
    PixelFont::draw(window, "DEFENSE     " + std::to_string(stats.Defense),
                    {458.f, 432.f}, 2.f, {210, 205, 194});
    PixelFont::draw(window, "T CLOSE", {458.f, 493.f}, 2.f, {255, 218, 112});
}
} // namespace Presentation
