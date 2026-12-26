#pragma once

#include "Characters/Character.h"
#include "Game/GameController.h"
#include "Inventory/Equipment.h"
#include "Inventory/Inventory.h"
#include "Items/ItemRegistry.h"
#include "Monsters/Monster.h"
#include "Monsters/MonsterRegistry.h"
#include "Presentation/Animation/BobAnimation.h"
#include "Presentation/Camera/FollowCamera.h"
#include "Presentation/UI/CharacterStatsPanel.h"
#include "Presentation/UI/EquipmentPanel.h"
#include "Presentation/UI/InventoryPanel.h"
#include "Presentation/World/ForestMap.h"

#include <SFML/Graphics.hpp>
#include <SFML/System/Clock.hpp>

#include <array>
#include <filesystem>
#include <memory>
#include <string>

/*
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
Graphic and Draw Map etc functions AI Generated
*/

namespace Presentation
{
class GameApp
{
public:
    GameApp(const std::filesystem::path& assetsDirectory,
            Character& player,
            const MonsterRegistry& monsterRegistry,
            GameController& gameController,
            Inventory& inventory,
            Equipment& equipment,
            ItemRegistry& itemRegistry);

    int run();

private:
    struct MonsterSpawn
    {
        int monsterId = 2001;
        sf::Vector2f position{};
        std::unique_ptr<Monster> monster;
        sf::Clock respawnTimer;
        bool waitingForRespawn = false;
    };

    void processEvents();
    void update(float deltaSeconds);
    void render();
    void drawActor(const sf::Texture& texture, sf::Vector2f position,
                   float targetHeight, float bobOffset);
    void drawHealthBar(sf::Vector2f position, float width, float height,
                       int current, int maximum, sf::Color fillColor);
    void drawHud();
    void handleMouseClick(sf::Vector2i position);
    void startNearbyFight();
    void setStatus(std::string message);

    Character& player;
    const MonsterRegistry& monsterRegistry;
    GameController& gameController;
    sf::RenderWindow window;
    sf::Texture mapTexture;
    std::array<sf::Texture, 10> monsterTextures;
    std::array<MonsterSpawn, 15> monsterSpawns;
    std::array<sf::Texture, 7> classTextures;
    std::array<sf::Texture, 33> itemTextures;
    sf::Texture equipmentPanelTexture;
    InventoryPanel inventoryPanel;
    EquipmentPanel equipmentPanel;
    CharacterStatsPanel statsPanel;
    FollowCamera camera{{1280.f, 720.f}};
    ForestMap forestMap;
    BobAnimation bobAnimation;
    sf::Clock frameClock;
    sf::Clock animationClock;
    sf::Clock statusClock;

    sf::Vector2f playerPosition{620.f, 770.f};
    bool playerMoving = false;
    bool inventoryOpen = false;
    bool equipmentOpen = false;
    bool statsOpen = false;
    std::string status;
};
} // namespace Presentation
