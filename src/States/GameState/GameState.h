//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef GAMESTATE_H
#define GAMESTATE_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../../GameObjects/Bullet/Bullet.h"
#include "../../GameObjects/Collectables/Base/Collectable.h"
#include "../../GameObjects/Player/Player.h"

#include "../../Managers/StateManager/State.h"
#include "../../Managers/SharedContext.h"
#include "../../Managers/SaveManager/SaveManager.h"
#include "../../Managers/EnemyManager/EnemyManager.h"

#include "../../UI/FeedbackFade/VignetteFade.h"
#include "../../UI/ItemSlot/ItemSlot.h"
#include "../../UI/NotificationFeed/NotificationFeed.h"
#include "../../UI/UIBar/UIBar.h"

#include "../../World/Camera.h"
#include "../../World/Tilemap/TileMap.h"
#include "../../World/Tileset/Tileset.h"
#include "../../World/Procedural/ProceduralGenerator.h"



class GameState : public State {

// Funcs
public:
    explicit GameState(SharedContext* context);
    void update(float dt) override;
    void render(sf::RenderWindow &window) override;

    // Events
    void handleKey(sf::Keyboard::Key key, float dt) override;
    void handleMouseButtons(const sf::Event& event) override;
    void handleMouseMove(int x, int y) override;
    void handleMouseScrolled(float delta) override;
    void handleResize(float width, float height) override;

private:
    // Save
    void saveGame();
    void modifySave();
    void loadSavedGame(const std::string& path);
    void fillSaveData(SaveData& data) const;

    // UI
    void setupUI();
    void updateUI(float dt);
    void updateOxygen(float dt);

    // Player
    void hurtPlayer(float amount);
    void handlePlayerDeath();
    sf::Vector2i chooseSafePlayerSpawn();
    void updateBullets(float dt);

    // Flags
    void handleRespawnFlag();
    void handleSaveFlags();
    void handlePlayerHurtFlags();

    // Collectables
    void handleCollectables(float dt);


// Vars
private:
    SharedContext* m_context;
    int m_world_interation_count = 15;

    // --- Save ---
    SaveData m_current_save_data;
    std::string m_current_save_path;

    // Player
    Player player;
    int enemy_bullet_damage = 10;
    int enemy_hit_damage = 5;
    int death_count = 0;

    std::vector<Bullet> bullets;
    int bullet_damage = 25;

    // Enemies
    const int ENEMY_POOL_SIZE = 128;

    // Collectables
    const int COLLECTABLE_POOL_SIZE = 128;
    const int NEEDED_SHIP_PARTS = 10;

    // --- UI ---
    sf::Sprite pp_vignette;

    // Health
    UIBar health_bar;
    VignetteFade player_hurt_effect;

    // Oxygen
    UIBar oxygen_bar;
    bool oxygen_low_colour = false;
    float oxygen_flash_timer = 0.0f;
    float oxygen_depreciation_rate = 1.2f; // ~ 2.5 minutes
    float no_oxygen_harm_amount = 20.0f;
    float oxygen_timer = 0.0f;

    // Ammo
    ItemSlot ammo_qty;
    bool ammo_low_colour = false;

    // Ship Parts
    ItemSlot ship_part_qty;

    // Notifications
    NotificationFeed notification_feed;


    // --- World & Tile Map ---
    TileMap tilemap;
    Tileset main_tileset;
    ProceduralGenerator generator;

    // --- Camera ---
    Camera m_camera;
    sf::Vector2i last_hovered_tile = {-1, -1};
};



#endif //GAMESTATE_H
