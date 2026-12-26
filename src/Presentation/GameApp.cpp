#include "Presentation/GameApp.h"

#include "Presentation/UI/PixelFont.h"
#include "Presentation/UI/UiDrawing.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

#include <SFML/Graphics/Image.hpp>
#include <SFML/Window/Mouse.hpp>
/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
GameApp::GameApp(const std::filesystem::path& assetsDirectory,
                 Character& playerCharacter,
                 const MonsterRegistry& registryOfMonsters,
                 GameController& controller,
                 Inventory& playerInventory,
                 Equipment& playerEquipment,
                 ItemRegistry& registry)
    : player(playerCharacter),
      monsterRegistry(registryOfMonsters),
      gameController(controller),
      window(sf::VideoMode({1280, 720}), "NIRO - The Veilwood"),
      inventoryPanel(playerCharacter, playerInventory, playerEquipment, registry,
                     equipmentPanelTexture, itemTextures),
      equipmentPanel(playerCharacter, playerInventory, playerEquipment, registry,
                     equipmentPanelTexture, itemTextures),
      statsPanel(playerCharacter, equipmentPanelTexture)
{
    const auto loadTexture = [](sf::Texture& texture, const std::filesystem::path& path)
    {
        if (!texture.loadFromFile(path.string()))
        {
            throw std::runtime_error("Could not load presentation asset: " + path.string());
        }
        texture.setSmooth(true);
    };

    loadTexture(mapTexture, assetsDirectory / "Environment" / "forest-clearing.png");
    loadTexture(equipmentPanelTexture, assetsDirectory / "UI" / "equipment-panel.png");

    constexpr std::array<const char*, 10> monsterSpriteNames{{
        "goblin", "orc-warrior", "ash-wolf", "briar-witch", "hollow-knight",
        "mire-stalker", "ember-drake", "bloodroot-treant", "bell-wraith", "cave-troll"}};
    for (std::size_t index = 0; index < monsterTextures.size(); ++index)
    {
        const std::string filename = "creature-" + std::to_string(index + 2001) + "-" +
                                     monsterSpriteNames[index] + ".png";
        loadTexture(monsterTextures[index], assetsDirectory / "Monsters" / filename);
    }

    constexpr std::array<int, 15> spawnMonsterIds{{
        2001, 2002, 2003, 2004, 2005,
        2006, 2007, 2008, 2009, 2010,
        2001, 2002, 2003, 2004, 2005}};
    constexpr std::array<sf::Vector2f, 15> spawnPositions{{
        {270.f, 300.f}, {520.f, 310.f}, {780.f, 300.f}, {1050.f, 290.f}, {1320.f, 310.f},
        {260.f, 520.f}, {520.f, 520.f}, {780.f, 530.f}, {1050.f, 520.f}, {1330.f, 530.f},
        {530.f, 600.f}, {270.f, 760.f}, {850.f, 800.f}, {1130.f, 850.f}, {1420.f, 800.f}}};
    for (std::size_t index = 0; index < monsterSpawns.size(); ++index)
    {
        MonsterSpawn& spawn = monsterSpawns[index];
        spawn.monsterId = spawnMonsterIds[index];
        spawn.position = spawnPositions[index];
        spawn.monster = std::make_unique<Monster>(
            monsterRegistry.getMonster(MonsterId(spawn.monsterId)));
    }

    constexpr std::array<const char*, 7> classSpriteNames{{
        "warrior", "mage", "archer", "assassin", "paladin", "necromancer", "druid"}};
    for (std::size_t index = 0; index < classTextures.size(); ++index)
    {
        const std::string filename = "class-" + std::to_string(index + 1) + "-" +
                                     classSpriteNames[index] + ".png";
        loadTexture(classTextures[index], assetsDirectory / "Characters" / filename);
    }
    for (std::size_t index = 0; index < itemTextures.size(); ++index)
    {
        const std::string filename = "item-" + std::to_string(index + 1001) + ".png";
        loadTexture(itemTextures[index], assetsDirectory / "Items" / filename);
    }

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
            if (inventoryPanel.hasPendingDelete())
            {
                if (keyEvent->code == sf::Keyboard::Key::Enter)
                {
                    setStatus(inventoryPanel.confirmDelete(true));
                }
                else if (keyEvent->code == sf::Keyboard::Key::Escape)
                {
                    setStatus(inventoryPanel.confirmDelete(false));
                }
                continue;
            }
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
            if (inventoryPanel.hasPendingDelete())
            {
                continue;
            }
            if (mouseEvent->button == sf::Mouse::Button::Left)
            {
                handleMouseClick(sf::Mouse::getPosition(window));
            }
            else if (mouseEvent->button == sf::Mouse::Button::Right && inventoryOpen)
            {
                inventoryPanel.requestDelete(sf::Mouse::getPosition(window));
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
    playerMoving = length > 0.f && player.isAlive() && !inventoryPanel.hasPendingDelete();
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

    for (MonsterSpawn& spawn : monsterSpawns)
    {
        if (spawn.waitingForRespawn && spawn.respawnTimer.getElapsedTime().asSeconds() >= 60.f)
        {
            spawn.monster = std::make_unique<Monster>(
                monsterRegistry.getMonster(MonsterId(spawn.monsterId)));
            spawn.waitingForRespawn = false;
        }
    }
    if (!status.empty() && statusClock.getElapsedTime().asSeconds() >= 3.f)
    {
        status.clear();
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
    const int classId = player.getClassId().getClassId();
    const std::size_t classIndex = classId >= 1 &&
            classId <= static_cast<int>(classTextures.size())
        ? static_cast<std::size_t>(classId - 1)
        : 0;
    const sf::Texture& playerTexture = classTextures[classIndex];
    for (std::size_t index = 0; index < monsterSpawns.size(); ++index)
    {
        const MonsterSpawn& spawn = monsterSpawns[index];
        if (spawn.monster && spawn.monster->isAlive() && spawn.position.y < playerPosition.y)
        {
            const std::size_t textureIndex = static_cast<std::size_t>(spawn.monsterId - 2001);
            drawActor(monsterTextures[textureIndex], spawn.position, 125.f,
                      bobAnimation.offset(elapsed + static_cast<float>(index) * 0.19f, false));
        }
    }
    drawActor(playerTexture, playerPosition, 132.f, playerBob);
    for (std::size_t index = 0; index < monsterSpawns.size(); ++index)
    {
        const MonsterSpawn& spawn = monsterSpawns[index];
        if (spawn.monster && spawn.monster->isAlive() && spawn.position.y >= playerPosition.y)
        {
            const std::size_t textureIndex = static_cast<std::size_t>(spawn.monsterId - 2001);
            drawActor(monsterTextures[textureIndex], spawn.position, 125.f,
                      bobAnimation.offset(elapsed + static_cast<float>(index) * 0.19f, false));
        }
    }

    const sf::Vector2f mouseWorldPosition =
        window.mapPixelToCoords(sf::Mouse::getPosition(window), camera.getView());
    const MonsterSpawn* hoveredMonster = nullptr;
    float hoveredDistanceSquared = 999999999.f;
    for (const MonsterSpawn& spawn : monsterSpawns)
    {
        if (!spawn.monster || !spawn.monster->isAlive())
        {
            continue;
        }
        const float dx = mouseWorldPosition.x - spawn.position.x;
        const float dy = mouseWorldPosition.y - (spawn.position.y - 55.f);
        if (std::abs(dx) > 65.f || std::abs(dy) > 75.f)
        {
            continue;
        }
        const float distanceSquared = dx * dx + dy * dy;
        if (distanceSquared < hoveredDistanceSquared)
        {
            hoveredDistanceSquared = distanceSquared;
            hoveredMonster = &spawn;
        }
    }
    if (hoveredMonster != nullptr)
    {
        const sf::Vector2f labelPosition{hoveredMonster->position.x - 100.f,
                                         hoveredMonster->position.y - 155.f};
        drawPanel(window, labelPosition, {200.f, 34.f});
        PixelFont::draw(window,
                        hoveredMonster->monster->getName() + " LV " +
                            std::to_string(hoveredMonster->monster->getLvl()),
                        {labelPosition.x + 8.f, labelPosition.y + 10.f}, 1.25f,
                        {255, 232, 190});
    }

    window.setView(window.getDefaultView());
    drawHud();
    if (equipmentOpen)
    {
        equipmentPanel.draw(window);
    }
    if (statsOpen)
    {
        statsPanel.draw(window);
    }
    if (inventoryOpen)
    {
        inventoryPanel.draw(window);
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
    PixelFont::draw(window, "NIRO / THE VEILWOOD", {36.f, 31.f}, 2.f, {238, 226, 190});
    PixelFont::draw(window, "PLAYER HP", {36.f, 55.f}, 2.f, {230, 230, 220});
    drawHealthBar({36.f, 75.f}, 220.f, 16.f, player.getActualHp(),
                  player.getMaxHp(), {70, 190, 100});
    PixelFont::draw(window, "LV " + std::to_string(player.getLvl()),
                    {276.f, 77.f}, 2.f, {255, 218, 112});

    const MonsterSpawn* nearestMonster = nullptr;
    float nearestDistanceSquared = 999999999.f;
    for (const MonsterSpawn& spawn : monsterSpawns)
    {
        if (!spawn.monster || !spawn.monster->isAlive())
        {
            continue;
        }
        const float dx = playerPosition.x - spawn.position.x;
        const float dy = playerPosition.y - spawn.position.y;
        const float distanceSquared = dx * dx + dy * dy;
        if (distanceSquared < nearestDistanceSquared)
        {
            nearestDistanceSquared = distanceSquared;
            nearestMonster = &spawn;
        }
    }

    drawPanel(window, {910.f, 18.f}, {350.f, 92.f});
    if (nearestMonster != nullptr)
    {
        PixelFont::draw(window, nearestMonster->monster->getName(),
                        {927.f, 31.f}, 2.f, {238, 226, 190});
        drawHealthBar({927.f, 58.f}, 310.f, 18.f,
                      nearestMonster->monster->getActualHp(),
                      nearestMonster->monster->getMaxHp(), {190, 73, 62});
    }
    else
    {
        PixelFont::draw(window, "ALL CREATURES RESPAWNING",
                        {927.f, 31.f}, 2.f, {238, 226, 190});
    }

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
            setStatus(inventoryStatus);
            return;
        }
    }
    if (equipmentOpen)
    {
        const std::string equipmentStatus = equipmentPanel.handleClick(position);
        if (!equipmentStatus.empty())
        {
            setStatus(equipmentStatus);
        }
    }
}

void GameApp::startNearbyFight()
{
    MonsterSpawn* nearestMonster = nullptr;
    float nearestDistanceSquared = 999999999.f;
    for (MonsterSpawn& spawn : monsterSpawns)
    {
        if (!spawn.monster || !spawn.monster->isAlive())
        {
            continue;
        }
        const float dx = playerPosition.x - spawn.position.x;
        const float dy = playerPosition.y - spawn.position.y;
        const float distanceSquared = dx * dx + dy * dy;
        if (distanceSquared < nearestDistanceSquared)
        {
            nearestDistanceSquared = distanceSquared;
            nearestMonster = &spawn;
        }
    }

    if (nearestMonster == nullptr)
    {
        setStatus("ALL CREATURES ARE RESPAWNING");
        return;
    }

    if (nearestDistanceSquared > 125.f * 125.f)
    {
        setStatus("MOVE CLOSER TO " + nearestMonster->monster->getName());
        return;
    }

    if (!player.isAlive())
    {
        setStatus("YOU ARE TOO WEAK TO FIGHT");
        return;
    }

    gameController.startCombat(*nearestMonster->monster, CombatState::NotStarted);
    if (player.isAlive() && !nearestMonster->monster->isAlive())
    {
        setStatus("VICTORY  +" + std::to_string(nearestMonster->monster->getExpReward()) +
                  " EXP  +" + std::to_string(nearestMonster->monster->getGoldReward()) + " GOLD");
        nearestMonster->waitingForRespawn = true;
        nearestMonster->respawnTimer.restart();
    }
    else if (!player.isAlive())
    {
        setStatus("YOU WERE DEFEATED");
    }
}

void GameApp::setStatus(std::string message)
{
    status = std::move(message);
    statusClock.restart();
}
} // namespace Presentation
