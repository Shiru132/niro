#include "Presentation/GameApp.h"

#include "Presentation/UI/PixelFont.h"
#include "Presentation/UI/UiDrawing.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include <SFML/Graphics/Image.hpp>
#include <SFML/Window/Mouse.hpp>
/*
Graphic and Draw functions AI Generated
Graphic and Draw functions AI Generated
Graphic and Draw functions AI Generated
*/

namespace Presentation
{
GameApp::GameApp(const std::filesystem::path& assetsDirectory,
                 Character& playerCharacter,
                 Monster& forestGoblin,
                 GameController& controller,
                 Inventory& playerInventory,
                 Equipment& playerEquipment,
                 ItemRegistry& registry)
    : player(playerCharacter),
      goblin(forestGoblin),
      gameController(controller),
      window(sf::VideoMode({1280, 720}), "NIRO - Forest Clearing"),
      inventoryPanel(playerCharacter, playerInventory, playerEquipment, registry,
                     potionTexture, abyssSwordTexture),
      equipmentPanel(playerCharacter, playerInventory, playerEquipment, registry,
                     equipmentPanelTexture, abyssSwordTexture),
      statsPanel(playerCharacter)
{
    const auto loadTexture = [](sf::Texture& texture, const std::filesystem::path& path)
    {
        if (!texture.loadFromFile(path.string()))
        {
            throw std::runtime_error("Could not load presentation asset: " + path.string());
        }
        texture.setSmooth(false);
    };

    loadTexture(mapTexture, assetsDirectory / "Environment" / "forest-clearing.png");
    loadTexture(playerTexture, assetsDirectory / "Characters" / "player.png");
    loadTexture(goblinTexture, assetsDirectory / "Monsters" / "forest-goblin.png");
    loadTexture(potionTexture, assetsDirectory / "Items" / "health-potion.png");
    loadTexture(abyssSwordTexture, assetsDirectory / "Items" / "abyss-sword.png");
    loadTexture(equipmentPanelTexture, assetsDirectory / "UI" / "equipment-panel.png");

    sf::Image appIcon;
    const std::filesystem::path iconPath = assetsDirectory / "UI" / "niro-app-icon.png";
    if (!appIcon.loadFromFile(iconPath.string()))
    {
        throw std::runtime_error("Could not load presentation asset: " + iconPath.string());
    }
    window.setIcon(appIcon.getSize(), appIcon.getPixelsPtr());

    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
}

int GameApp::run()
{
    while (window.isOpen())
    {
        const float deltaSeconds = std::min(frameClock.restart().asSeconds(), 0.05f);
        processEvents();
        update(deltaSeconds);
        render();
    }
    return 0;
}

void GameApp::processEvents()
{
    while (const auto event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyEvent->code == sf::Keyboard::Key::Escape)
            {
                window.close();
            }
            else if (keyEvent->code == sf::Keyboard::Key::I)
            {
                inventoryOpen = !inventoryOpen;
            }
            else if (keyEvent->code == sf::Keyboard::Key::C)
            {
                equipmentOpen = !equipmentOpen;
            }
            else if (keyEvent->code == sf::Keyboard::Key::T)
            {
                statsOpen = !statsOpen;
            }
            else if (keyEvent->code == sf::Keyboard::Key::E)
            {
                startNearbyFight();
            }
        }

        if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mouseEvent->button == sf::Mouse::Button::Left)
            {
                handleMouseClick(sf::Mouse::getPosition(window));
            }
        }
    }
}

void GameApp::update(float deltaSeconds)
{
    sf::Vector2f direction{};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
    {
        direction.y -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
    {
        direction.y += 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        direction.x -= 1.f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        direction.x += 1.f;
    }

    const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    playerMoving = length > 0.f && player.isAlive();
    if (playerMoving)
    {
        direction.x /= length;
        direction.y /= length;
        constexpr float moveSpeed = 220.f;
        const sf::Vector2f movement{direction.x * moveSpeed * deltaSeconds,
                                    direction.y * moveSpeed * deltaSeconds};

        const sf::Vector2f horizontal{playerPosition.x + movement.x, playerPosition.y};
        if (forestMap.canMoveTo(horizontal, 18.f))
        {
            playerPosition.x = horizontal.x;
        }

        const sf::Vector2f vertical{playerPosition.x, playerPosition.y + movement.y};
        if (forestMap.canMoveTo(vertical, 18.f))
        {
            playerPosition.y = vertical.y;
        }
    }

    camera.follow(playerPosition, mapTexture.getSize());
}

void GameApp::render()
{
    window.clear({20, 27, 25});
    window.setView(camera.getView());

    sf::Sprite mapSprite(mapTexture);
    mapSprite.setPosition({0.f, 0.f});
    window.draw(mapSprite);

    const float elapsed = animationClock.getElapsedTime().asSeconds();
    const float playerBob = bobAnimation.offset(elapsed, playerMoving);
    const float goblinBob = bobAnimation.offset(elapsed + 0.9f, false);
    if (playerPosition.y < goblinPosition.y)
    {
        drawActor(playerTexture, playerPosition, 132.f, playerBob);
        drawActor(goblinTexture, goblinPosition, 145.f, goblinBob);
    }
    else
    {
        drawActor(goblinTexture, goblinPosition, 145.f, goblinBob);
        drawActor(playerTexture, playerPosition, 132.f, playerBob);
    }

    window.setView(window.getDefaultView());
    drawHud();
    if (inventoryOpen)
    {
        inventoryPanel.draw(window);
    }
    if (equipmentOpen)
    {
        equipmentPanel.draw(window);
    }
    if (statsOpen)
    {
        statsPanel.draw(window);
    }
    window.display();
}

void GameApp::drawActor(const sf::Texture& texture, sf::Vector2f position,
                        float targetHeight, float bobOffset)
{
    sf::CircleShape shadow(42.f, 24);
    shadow.setOrigin({42.f, 42.f});
    shadow.setScale({1.f, 0.28f});
    shadow.setPosition(position);
    shadow.setFillColor({15, 22, 18, 110});
    window.draw(shadow);

    sf::Sprite sprite(texture);
    const sf::Vector2u size = texture.getSize();
    sprite.setOrigin({static_cast<float>(size.x) * 0.5f,
                      static_cast<float>(size.y) * 0.9f});
    const float scale = targetHeight / static_cast<float>(size.y);
    sprite.setScale({scale, scale});
    sprite.setPosition({position.x, position.y + bobOffset});
    window.draw(sprite);
}

void GameApp::drawHealthBar(sf::Vector2f position, float width, float height,
                            int current, int maximum, sf::Color fillColor)
{
    sf::RectangleShape background({width, height});
    background.setPosition(position);
    background.setFillColor({48, 47, 42, 255});
    background.setOutlineColor({185, 164, 112, 220});
    background.setOutlineThickness(1.f);
    window.draw(background);

    const float ratio = maximum > 0
        ? std::clamp(static_cast<float>(current) / static_cast<float>(maximum), 0.f, 1.f)
        : 0.f;
    sf::RectangleShape fill({std::max(0.f, (width - 4.f) * ratio), height - 4.f});
    fill.setPosition({position.x + 2.f, position.y + 2.f});
    fill.setFillColor(fillColor);
    window.draw(fill);
}

void GameApp::drawHud()
{
    drawPanel(window, {20.f, 18.f}, {350.f, 112.f});
    PixelFont::draw(window, "NIRO / FOREST CLEARING", {36.f, 31.f}, 2.f, {238, 226, 190});
    PixelFont::draw(window, "PLAYER HP", {36.f, 55.f}, 2.f, {230, 230, 220});
    drawHealthBar({36.f, 75.f}, 220.f, 16.f, player.getActualHp(),
                  player.getMaxHp(), {70, 190, 100});
    PixelFont::draw(window, "LV " + std::to_string(player.getLvl()),
                    {276.f, 77.f}, 2.f, {255, 218, 112});

    drawPanel(window, {910.f, 18.f}, {350.f, 92.f});
    PixelFont::draw(window, goblin.isAlive() ? "FOREST GOBLIN" : "GOBLIN DEFEATED",
                    {927.f, 31.f}, 2.f, {238, 226, 190});
    drawHealthBar({927.f, 58.f}, 310.f, 18.f, goblin.getActualHp(),
                  goblin.getMaxHp(), {190, 73, 62});

    drawPanel(window, {160.f, 650.f}, {960.f, 48.f});
    PixelFont::draw(window, "WASD MOVE    E FIGHT    I INVENTORY    C EQUIPMENT    T STATS",
                    {180.f, 668.f}, 2.f, {238, 226, 190});

    if (!status.empty())
    {
        drawPanel(window, {260.f, 145.f}, {760.f, 48.f});
        PixelFont::draw(window, status, {278.f, 162.f}, 2.f, {255, 235, 190});
    }
}

void GameApp::handleMouseClick(sf::Vector2i position)
{
    if (inventoryOpen)
    {
        const std::string inventoryStatus = inventoryPanel.handleClick(position);
        if (!inventoryStatus.empty())
        {
            status = inventoryStatus;
            return;
        }
    }
    if (equipmentOpen)
    {
        const std::string equipmentStatus = equipmentPanel.handleClick(position);
        if (!equipmentStatus.empty())
        {
            status = equipmentStatus;
        }
    }
}

void GameApp::startNearbyFight()
{
    if (!goblin.isAlive())
    {
        status = "THE CLEARING IS SAFE";
        return;
    }

    const float dx = playerPosition.x - goblinPosition.x;
    const float dy = playerPosition.y - goblinPosition.y;
    if (dx * dx + dy * dy > 125.f * 125.f)
    {
        status = "MOVE CLOSER TO THE GOBLIN";
        return;
    }

    if (!player.isAlive())
    {
        status = "YOU ARE TOO WEAK TO FIGHT";
        return;
    }

    gameController.startCombat(goblin, CombatState::NotStarted);
    if (player.isAlive() && !goblin.isAlive())
    {
        status = "VICTORY  +" + std::to_string(goblin.getExpReward()) + " EXP  +" +
                 std::to_string(goblin.getGoldReward()) + " GOLD";
    }
    else if (!player.isAlive())
    {
        status = "YOU WERE DEFEATED";
    }
}
} // namespace Presentation
