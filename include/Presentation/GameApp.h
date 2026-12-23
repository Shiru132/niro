#pragma once

#include "Characters/Character.h"
#include "Game/GameController.h"
#include "Inventory/Equipment.h"
#include "Inventory/Inventory.h"
#include "Items/ItemRegistry.h"
#include "Monsters/Monster.h"
#include "Presentation/Animation/BobAnimation.h"
#include "Presentation/Camera/FollowCamera.h"
#include "Presentation/UI/CharacterStatsPanel.h"
#include "Presentation/UI/EquipmentPanel.h"
#include "Presentation/UI/InventoryPanel.h"
#include "Presentation/World/ForestMap.h"

#include <SFML/Graphics.hpp>

#include <filesystem>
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
            Monster& goblin,
            GameController& gameController,
            Inventory& inventory,
            Equipment& equipment,
            ItemRegistry& itemRegistry);

    int run();

private:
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

    Character& player;
    Monster& goblin;
    GameController& gameController;
    sf::RenderWindow window;
    sf::Texture mapTexture;
    sf::Texture playerTexture;
    sf::Texture goblinTexture;
    sf::Texture potionTexture;
    sf::Texture abyssSwordTexture;
    sf::Texture equipmentPanelTexture;
    InventoryPanel inventoryPanel;
    EquipmentPanel equipmentPanel;
    CharacterStatsPanel statsPanel;
    FollowCamera camera{{960.f, 540.f}};
    ForestMap forestMap;
    BobAnimation bobAnimation;
    sf::Clock frameClock;
    sf::Clock animationClock;

    sf::Vector2f playerPosition{620.f, 770.f};
    sf::Vector2f goblinPosition{835.f, 560.f};
    bool playerMoving = false;
    bool inventoryOpen = false;
    bool equipmentOpen = false;
    bool statsOpen = false;
    std::string status;
};
} // namespace Presentation
