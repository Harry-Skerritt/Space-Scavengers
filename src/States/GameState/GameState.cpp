//
// Created by Harry Skerritt on 27/02/2026.
//

#include "GameState.h"

#include "../../Game.h"
#include "../../UI/UIColourPalette.h"
#include "../../Tools.h"
#include "../../Managers/SaveManager/SaveManager.h"
#include "../../Managers/TextureManager/TextureManager.h"
#include "../../UI/UIBar/UIBar.h"
#include "../GameOverState/GameOverState.h"
#include "../MainMenuState/MainMenuState.h"
#include "../PauseMenuState/PauseMenuState.h"

// Todo:
// - Add Ship Parts
// - Add win state
// - Add Opening Cut scene / lore
// - Allow pathfinding to not be used on [Shift]
// - Add noise variation to world

// - Add Shooting - Done
// - Add Enemies - Done

GameState::GameState(SharedContext* context) :
    m_context(context),
    tilemap(context->tilemap_size.x, context->tilemap_size.y),
    player(context, &tilemap),
    generator(&tilemap),
    notification_feed(m_context->fonts->getFont("space-ranger"))
{

    main_tileset.setTexture(
        m_context->textures->getTexture("temp-moon-tileset"),{ 64, 64 });

    tilemap.setTileset(main_tileset, TileLayer::BACKGROUND);

    // Window
    const auto window_size = static_cast<sf::Vector2f>(m_context->window->getSize());
    GameState::handleResize(window_size.x, window_size.y);

    SaveManager::getInstance().setSaveDirectory("../Data/Saves/");

    // Camera
    m_camera.setCameraMaxZoom(6.0f);
    m_camera.setCameraMinZoom(0.9f);
    m_camera.setFollowTarget(&player);

    // World Gen
    generator.setFillPercent(0.55f);


    // Handle Loading a Save
    if (!m_context->file_to_load.empty()) {
        // IS loading a save
        loadSavedGame(m_context->file_to_load);

        if (!player.isPlayerAlive()) {
            // Player Dead
            // Todo: Show death / lose screen
        }
    } else {
        // IS NOT loading a save


        // World Generator
        generator.generateMap(m_world_interation_count);
        tilemap.initOccupancyMap();
        m_context->tilemap = &tilemap;

        // Item placement
        m_context->collectable_manager->setPoolSize(COLLECTABLE_POOL_SIZE);
        m_context->collectable_manager->initialisePool(m_context);

        generator.placeCollectables(m_context);
        generator.placeEnemySpawners(m_context);

        // Camera
        m_camera.setCameraMode(CameraMode::FOLLOWING);

        // Player
        player.setPlayerSpawn(chooseSafePlayerSpawn());
        player.respawnPlayer();
        m_context->player = &player;

        // Enemy Pool
        m_context->enemy_manager->setPoolSize(ENEMY_POOL_SIZE);
        m_context->enemy_manager->initialisePool(context, &tilemap);

        // UI
        setupUI();

        // Create Initial Save
        saveGame(); // Todo: Reinstate
    }
}

void GameState::update(float dt) {
    // World
    tilemap.updateOccupancyMap(m_context);

    // Player
    player.update(dt);

    // Camera
    const auto window = m_context->window;
    m_camera.updateMovement(window);

    // --- Enemies ---
    m_context->enemy_manager->update(dt);
    m_context->enemy_manager->updateSpawners(m_context, dt);

    // --- Flags ---
    handleRespawnFlag();
    handleSaveFlags();
    handlePlayerHurtFlags();

    // --- Collectables ---
    handleCollectables(dt);

    // --- Player ---
    updateOxygen(dt);
    handlePlayerDeath();
    updateBullets(dt);

    // --- UI ---
    updateUI(dt);

}

void GameState::render(sf::RenderWindow &window) {
    if (m_context->save_and_quit_requested) return;

    window.setView(*m_camera.getCameraView());
    tilemap.renderGrid(window, sf::RenderStates::Default);

    window.draw(player);

    // Collectables
    m_context->collectable_manager->render(&window);
    // Bullets
    for (auto& bullet : bullets) {
        window.draw(bullet);

        sf::RectangleShape rect;
        rect.setFillColor(sf::Color::Transparent);
        rect.setPosition(bullet.getGlobalBounds().getPosition());
        rect.setSize(bullet.getGlobalBounds().getSize());
        rect.setOutlineColor(sf::Color::Black);
        rect.setOutlineThickness(2.0f);
        window.draw(rect);
    }

    // Enemies
    m_context->enemy_manager->render(&window);


    // UI
    sf::View ui_view(sf::FloatRect(0, 0, window.getSize().x, window.getSize().y));
    window.setView(ui_view);

    window.draw(pp_vignette);
    window.draw(player_hurt_effect);
    window.draw(oxygen_bar);
    window.draw(health_bar);
    window.draw(ammo_qty);
    window.draw(ship_part_qty);
    window.draw(notification_feed);
}

// --- Save ---
// Only used when making a new save or there is not a save file
void GameState::saveGame() {
    SaveData save_data;
    fillSaveData(save_data);

    std::string save_path =
        SaveManager::getInstance().saveGame(SaveManager::getInstance().getSaveFileName(), save_data);
    m_current_save_data = save_data;
    m_current_save_path = save_path;
}

// Used for manual or autosaving in a LOADED game
void GameState::modifySave() {
    if (m_current_save_path.empty()) {
        std::cerr << "[GameState] ModifySave: No save file was specified." << std::endl;
        saveGame();
        return;
    }

    fillSaveData(m_current_save_data);

    SaveManager::getInstance().saveGame(m_current_save_path, m_current_save_data);
    std::cout << "[GameState] Amended save file: " << m_current_save_path << std::endl;
}

void GameState::loadSavedGame(const std::string &path) {
    auto loaded_data = SaveManager::getInstance().loadGame(path);
    if (!loaded_data.has_value()) return;

    m_current_save_data = loaded_data.value();
    m_current_save_path = path;

    auto data = loaded_data.value();


    // World
    m_context->tilemap_size = { data.tile_map_x, data.tile_map_y };
    tilemap.setWorldSize(m_context->tilemap_size);
    generator.generateMap(m_world_interation_count, data.world_seed);
    tilemap.initOccupancyMap();
    m_context->tilemap = &tilemap;
    m_context->debug_mode = data.debug_mode;

    // Camera
    m_camera.setCameraMode(data.camera_mode);
    m_camera.setCameraZoom(data.camera_zoom);

    // Player
    player.setGridPos({ data.player_x, data.player_y });
    player.setPlayerSpawn({ data.player_spawn_x, data.player_spawn_y });
    player.setHealth(data.player_health);
    player.setOxygen(data.player_oxygen);
    player.setPlayerAlive(data.player_alive);
    player.setAmmo(data.player_ammo);
    death_count = data.death_count;
    m_context->player = &player;

    // Items
    m_context->collectable_manager->clearPool();
    m_context->collectable_manager->setPoolSize(COLLECTABLE_POOL_SIZE);
    m_context->collectable_manager->initialisePool(m_context);
    std::cout << "[GameState] Loading " << data.items.size() << " items from save." << std::endl;

    for (const auto& item_data : data.items) {
        if (item_data.item_type == "oxygen_tank") {
            std::cout << "[GameState] Spawning Oxygen Tank at " << item_data.grid_x << ", " << item_data.grid_y << std::endl;
            m_context->collectable_manager->summonCollectable(
                CollectableTypes::OXYGEN,
                {item_data.grid_x, item_data.grid_y},
                m_context);
        }
        else if (item_data.item_type == "health_pack") {
            std::cout << "[GameState] Spawning Health Pack at " << item_data.grid_x << ", " << item_data.grid_y << std::endl;
            m_context->collectable_manager->summonCollectable(
            CollectableTypes::HEALTH,
                {item_data.grid_x, item_data.grid_y},
                 m_context);
        }
        else if (item_data.item_type == "ammo_pickup") {
            std::cout << "[GameState] Spawning Ammo at " << item_data.grid_x << ", " << item_data.grid_y << std::endl;
            m_context->collectable_manager->summonCollectable(
                CollectableTypes::AMMO,
                {item_data.grid_x, item_data.grid_y},
                m_context);
        }
        else {
            std::cerr << "[GameState] Unknown item type in save: " << item_data.item_type << std::endl;
        }
    }

    // Enemies
    m_context->enemy_manager->clearPool();
    m_context->enemy_manager->setPoolSize(data.enemy_pool_size);
    m_context->enemy_manager->initialisePool(m_context, &tilemap);
    std::cout << "[GameState] Loading " << data.enemies.size() << " enemies from save." << std::endl;

    for (const auto& enemy_data : data.enemies) {
        if (enemy_data.enemy_type == "Alien") {
            std::cout << "[GameState] Spawning Alien at " << enemy_data.grid_x << ", " << enemy_data.grid_y << std::endl;
            m_context->enemy_manager->summonEnemy(
                EnemyType::ALIEN,
                { enemy_data.grid_x, enemy_data.grid_y },
                &player, m_context, &tilemap);
        }
        else if (enemy_data.enemy_type == "Martian") {
            std::cout << "[GameState] Spawning Martian at " << enemy_data.grid_x << ", " << enemy_data.grid_y << std::endl;
            m_context->enemy_manager->summonEnemy(
                EnemyType::MARTIAN,
                { enemy_data.grid_x, enemy_data.grid_y },
                &player, m_context, &tilemap);
        }
        else {
            std::cerr << "[GameState] Unknown item type in save: " << enemy_data.enemy_type << std::endl;
        }
    }

    // Spawners
    m_context->enemy_manager->clearSpawners();
    auto spawners = m_context->enemy_manager->getSpawners();
    spawners.reserve(data.spawners.size());
    std::cout << "[GameState] Loading " << data.spawners.size() << " spawners from save." << std::endl;

    for (const auto& spawner : data.spawners) {
        if (spawner.enemy_type == "Alien") {
            std::cout << "[GameState] Adding Alien spawner at " << spawner.grid_x << ", " << spawner.grid_y << std::endl;

            EnemySpawner enemy_spawner;
            enemy_spawner.spawner_id = spawner.id;
            enemy_spawner.type = EnemyType::ALIEN;
            enemy_spawner.spawner_active = spawner.is_active;
            enemy_spawner.pos = { spawner.grid_x, spawner.grid_y };

            enemy_spawner.spawn_chance = 0.15f;
            enemy_spawner.spawner_radius = 6;
            enemy_spawner.max_enemies_surrounding = 6;

            m_context->tilemap->setTile(spawner.grid_x, spawner.grid_y, { 7, -1, false });
            m_context->enemy_manager->addSpawner(enemy_spawner);
        }
        else if (spawner.enemy_type == "Martian") {
            std::cout << "[GameState] Adding Martian spawner at " << spawner.grid_x << ", " << spawner.grid_y << std::endl;

            EnemySpawner enemy_spawner;
            enemy_spawner.spawner_id = spawner.id;
            enemy_spawner.type = EnemyType::MARTIAN;
            enemy_spawner.spawner_active = spawner.is_active;
            enemy_spawner.pos = { spawner.grid_x, spawner.grid_y };

            enemy_spawner.spawn_chance = 0.2f;
            enemy_spawner.spawner_radius = 6;
            enemy_spawner.max_enemies_surrounding = 6;

            m_context->tilemap->setTile(spawner.grid_x, spawner.grid_y, { 7, -1, false });
            m_context->enemy_manager->addSpawner(enemy_spawner);
        }
        else {
            std::cerr << "[GameState] Unknown spawner type in save: " << spawner.enemy_type << std::endl;
        }
    }


    setupUI(); // Ensure it has saved values
}

void GameState::fillSaveData(SaveData &data) const {
    // World
    data.tile_map_x = tilemap.getWidth();
    data.tile_map_y = tilemap.getHeight();
    data.world_seed = generator.getWorldSeed();
    data.debug_mode = m_context->debug_mode;

    // Camera
    data.camera_mode = m_camera.getCameraMode();
    data.camera_zoom = m_camera.getCameraZoom();

    // Player
    data.player_x = player.getGridPos().x;
    data.player_y = player.getGridPos().y;
    data.player_spawn_x = player.getPlayerSpawn().x;
    data.player_spawn_y = player.getPlayerSpawn().y;
    data.player_health = player.getHealth();
    data.player_oxygen = player.getOxygen();
    data.player_alive = player.isPlayerAlive();
    data.player_ammo = player.getAmmo();
    data.death_count = death_count;

    // Items
    data.items.clear();
    data.item_pool_size = m_context->collectable_manager->getPoolSize();
    const auto& item_pool = m_context->collectable_manager->getPool();

    for (const auto& item : item_pool) {
        if (item.object && item.type != CollectableTypes::UNKNOWN) {
            ItemSaveData item_data;
            item_data.id = item.collectable_id;
            item_data.item_type = Tools::collectableTypeToString(item.type);
            item_data.grid_x = item.object->getGridPos().x;
            item_data.grid_y = item.object->getGridPos().y;

            data.items.push_back(item_data);
        }
    }
    data.item_count = static_cast<int>(data.items.size());

    // Enemies
    data.enemies.clear();
    data.enemy_pool_size = m_context->enemy_manager->getPoolSize();
    const auto& enemy_pool = m_context->enemy_manager->getPool();

    for (const auto& enemy : enemy_pool) {
        if (enemy.object && enemy.type != EnemyType::UNKNOWN) {
            EnemySaveData enemy_data;
            enemy_data.id = enemy.enemy_id;
            enemy_data.enemy_type = Tools::enemyTypeToString(enemy.type);
            enemy_data.grid_x = enemy.object->getGridPos().x;
            enemy_data.grid_y = enemy.object->getGridPos().y;

            data.enemies.push_back(enemy_data);
        }
    }
    data.enemy_count = static_cast<int>(data.enemies.size());

    // Spawners
    data.spawners.clear();
    const auto& spawners = m_context->enemy_manager->getSpawners();

    for (const auto& spawner : spawners) {
        if (spawner.type != EnemyType::UNKNOWN) {
            SpawnerSaveData spawner_data;
            spawner_data.id = spawner.spawner_id;
            spawner_data.enemy_type = Tools::enemyTypeToString(spawner.type);
            spawner_data.is_active = spawner.spawner_active;
            spawner_data.grid_x = spawner.pos.x;
            spawner_data.grid_y = spawner.pos.y;

            data.spawners.push_back(spawner_data);
        }
    }
    data.spawner_count = static_cast<int>(data.spawners.size());
}


// --- UI ---
void GameState::setupUI() {
    auto window = m_context->window;
    if (!window) return;

    sf::Vector2f window_size = static_cast<sf::Vector2f>(window->getSize());
    float ui_scale = window_size.y / 720.0f;

    // Vignettes
    pp_vignette.setTexture(*m_context->textures->getTexture("ui-vignette"));
    pp_vignette.setScale(
        static_cast<float>(window_size.x) / pp_vignette.getLocalBounds().width,
        static_cast<float>(window_size.y) / pp_vignette.getLocalBounds().height
    );

    player_hurt_effect.setTexture(m_context->textures->getTexture("ui-hurt-vignette"));
    player_hurt_effect.setFadeTimes(0.1f, 0.1f, 0.01f);

    // Oxygen Bar
    oxygen_bar.setOutlineColour(UIPalette::oxygen_outline_colour);
    oxygen_bar.setOutlineThickness(4.0f);
    oxygen_bar.setPosition(Tools::getPositionScaling(
        *window,
        { 0.0, 550.0f }
    ));
    oxygen_bar.setSize({ 310.0f * ui_scale, 40.0f * ui_scale });
    oxygen_bar.setGradientTexture(m_context->textures->getTexture("ui-bar-gradient"));
    oxygen_bar.setGradientColour(UIPalette::oxygen_fill_colour);
    oxygen_bar.setIconTexture(m_context->textures->getTexture("ui-oxygen-icon"));



    // Health Bar
    health_bar.setOutlineColour(UIPalette::health_outline_colour);
    health_bar.setOutlineThickness(4.0f);
    health_bar.setPosition(Tools::getPositionScaling(
        *window,
        { 0.0,  610.0f }
    ));
    health_bar.setSize({ 280.0f * ui_scale, 40.0f * ui_scale });
    health_bar.setGradientTexture(m_context->textures->getTexture("ui-bar-gradient"));
    health_bar.setGradientColour(UIPalette::health_fill_colour);
    health_bar.setFillPercent(player.getHealthPercentage());
    health_bar.setIconTexture(m_context->textures->getTexture("ui-health-icon"));


    // Ammo Slot
    ammo_qty.setPosition(Tools::getPositionScaling(
        *window,
        { 0.0,  660.0f }
    ));
    ammo_qty.setFont(m_context->fonts->getFont("dream-mma"));
    ammo_qty.setTextColour(sf::Color::White);
    ammo_qty.setIconTexture(m_context->textures->getTexture("collectable-ammo"));
    ammo_qty.setTextSize(20);
    ammo_qty.setSize({ 140.0f * ui_scale, 50.0f * ui_scale });
    ammo_qty.setItemAmount(player.getAmmo());

    // Ship Part
    ship_part_qty.setPosition(Tools::getPositionScaling(
        *window,
        { 150.0,  660.0f }
    ));
    ship_part_qty.setFont(m_context->fonts->getFont("dream-mma"));
    ship_part_qty.setTextColour(sf::Color::White);
    ship_part_qty.setIconTexture(m_context->textures->getTexture("collectable-oxygen"));
    ship_part_qty.setTextSize(20);
    ship_part_qty.setSize({ 140.0f * ui_scale, 50.0f * ui_scale });
    ship_part_qty.setItemAmount(0);
}

void GameState::updateUI(float dt) {
    // -- Health --
    player_hurt_effect.update(dt);
    health_bar.setFillPercent(player.getHealthPercentage());

    // -- Oxygen --
    oxygen_bar.setFillPercent(player.getOxygenPercentage());

    // Handle O2 flash when low
    if (player.getOxygen() <= 10.0f && player.getOxygen() > 0.0f) {
        oxygen_flash_timer += dt;

        // Once a second
        while (oxygen_flash_timer >= 0.5f) {
            oxygen_flash_timer -= 0.5f;
            oxygen_low_colour = !oxygen_low_colour;

            if (oxygen_low_colour) {
                oxygen_bar.setBackgroundColour(UIPalette::oxygen_low_colour);
            } else {
                oxygen_bar.setBackgroundColour(sf::Color::Transparent);
            }
        }
    }

    if (player.getOxygen() <= 0.0f) {
        oxygen_bar.setBackgroundColour(sf::Color::Transparent);
    }

    // -- Ammo --
    ammo_qty.setItemAmount(player.getAmmo());
    if (player.getAmmo() <= 10) {
        ammo_qty.setTextColour(sf::Color::Red);
    } else {
        ammo_qty.setTextColour(sf::Color::White);
    }

    // --- Notifications ---
    notification_feed.update(dt);
}


// --- Player ---
void GameState::updateOxygen(float dt) {
    oxygen_timer += dt;

    // Once a second
    while (oxygen_timer >= 1.0f) {
        oxygen_timer -= 1.0f;

        if (player.getOxygen() > 0.0f) {
            player.changeOxygen(-oxygen_depreciation_rate);
        } else if (player.isPlayerAlive()) {
            // Player out of oxygen;
            hurtPlayer(-no_oxygen_harm_amount);
        }
    }
}

void GameState::handlePlayerDeath() {
    if (player.getHealth() <= 0.0f) {
        player.setPlayerAlive(false);

        if (player.getOxygen() <= 0.0f) {
            m_context->death_message = "You ran out of oxygen!";
        } else {
            m_context->death_message = "You were killed!";
        }

        death_count++;
        m_context->state_manager->pushState(std::make_unique<GameOverState>(m_context));
    }
}

void GameState::hurtPlayer(float amount) {
    player.changeHealth(amount);
    player_hurt_effect.startFeedback();
}

sf::Vector2i GameState::chooseSafePlayerSpawn() {
    sf::Vector2i tilemap_size = m_context->tilemap_size;
    sf::Vector2i world_centre = {tilemap_size.x / 2, tilemap_size.y / 2};

    // Spawn in the centre if that's possible
    if (Tile* t = tilemap.getTile(world_centre.x, world_centre.y); t && !t->is_solid) {
        return world_centre;
    }

    // Find the closest to the centre that is spawnable
    for (int radius = 1; radius < std::max(tilemap_size.x, tilemap_size.y); ++radius) {
        for (int x = world_centre.x - radius; x <= world_centre.x + radius; ++x) {
            for (int y = world_centre.y - radius; y <= world_centre.y + radius; ++y) {

                if (x == world_centre.x - radius || x == world_centre.x + radius ||
                    y == world_centre.y - radius || y == world_centre.y + radius) {
                    if (Tile* t = tilemap.getTile(x, y); t && !t->is_solid) {
                        return { x, y };
                    }
                }
            }
        }
    }

    // Fallback
    return { 0, 0 };
}

void GameState::updateBullets(float dt) {
    for (auto& bullet : bullets) {
        bullet.update(dt);

        sf::Vector2f bullet_world_pos = bullet.getPosition();
        sf::Vector2i grid_pos = tilemap.worldToGrid(bullet_world_pos);

        if (tilemap.inBounds(grid_pos.x, grid_pos.y)) {
            if (tilemap.getTile(grid_pos.x, grid_pos.y)->is_solid) {
                bullet.setDead();
            }
        }

        auto& enemy_pool = m_context->enemy_manager->getPool();
        for (auto& enemy : enemy_pool) {
            if (enemy.type == EnemyType::UNKNOWN) continue;

            // bullet.getGlobalBounds().contains(enemy.object->getSpritePos())
            if (bullet.getGlobalBounds().intersects(enemy.object->getGlobalBounds())) {
                enemy.object->enemyHit(-bullet_damage);
                bullet.setDead();

                if (enemy.object->getHealth() <= 0.0f) {
                    m_context->enemy_manager->destroyEnemy(enemy.enemy_id);
                    notification_feed.addNotification("Enemy Killed");
                }
                break;
            }
        }
    }

    std::erase_if(bullets,
                  [](const Bullet& b) { return b.isDead(); });
}


// --- Flags ---
void GameState::handleRespawnFlag() {
    if (!m_context->respawn_requested) return;

    player.respawnPlayer();

    oxygen_timer = 0.0f;
    oxygen_flash_timer = 0.0f;
    oxygen_bar.setBackgroundColour(sf::Color::Transparent);

    modifySave();

    m_context->respawn_requested = false;
}

void GameState::handleSaveFlags() {
    if (m_context->save_requested) {
        modifySave();
        m_context->save_requested = false;
    }

    if (m_context->save_and_quit_requested) {
        modifySave();
        m_context->save_and_quit_requested = false;
        m_context->file_to_load = "";
        m_context->state_manager->changeState(std::make_unique<MainMenuState>(m_context));
    }
}

void GameState::handlePlayerHurtFlags() {
    if (m_context->player_hit_by_bullet) {
        hurtPlayer(-enemy_bullet_damage);
        m_context->player_hit_by_bullet = false;
    }

    if (m_context->player_hit_by_martian) {
        hurtPlayer(-enemy_hit_damage);
        m_context->player_hit_by_martian = false;
    }
}



// --- Collectables ---
void GameState::handleCollectables(float dt) {
    auto& collectables = m_context->collectable_manager->getPool();
    m_context->collectable_manager->update(dt);
    for (auto& collectable : collectables) {

        // Handle collision with collectable objects
        if (collectable.object->getGlobalBounds().contains(player.getSpritePos())) {
            collectable.object->onPickup(&player);

            auto collectable_type = Tools::collectableTypeToString(collectable.type);
            std::string msg;

            if (collectable_type == "oxygen_tank")
                msg = "+20 Oxygen";

            if (collectable_type == "health_pack")
                msg = "+20 Health";

            if (collectable_type == "ammo_pickup")
                msg = "+10 Ammo";


            notification_feed.addNotification( msg);
            m_context->collectable_manager->destroyCollectable(collectable.collectable_id);
        }
    }
}



// --- Event Handlers ---
void GameState::handleResize(const float width, const float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);

    std::cout << "Resize: " << width << ", " << height << std::endl;

    sf::FloatRect default_view(0, 0, width, height);
    m_context->window->setView(sf::View(default_view));

    setupUI();
}

void GameState::handleKey(sf::Keyboard::Key key, float dt) {
    // Pause Menu
    if (key == sf::Keyboard::Escape) {
        m_context->state_manager->pushState(std::make_unique<PauseMenuState>(m_context));
    }

    // Debug
    if (key == sf::Keyboard::F5) {
        m_context->debug_mode = !m_context->debug_mode;
        std::string msg = "Debug Mode: " + std::string(m_context->debug_mode ? "Enabled" : "Disabled");
        notification_feed.addNotification(msg);
    }

    // Camera Modes
    if (key == sf::Keyboard::F1) {
        std::cout << "[Camera] Mode Switched to: Static" << std::endl;
        notification_feed.addNotification("Camera Mode [Static]");
        m_camera.setCameraMode(CameraMode::STATIC);
    }

    if (key == sf::Keyboard::F2) {
        std::cout << "[Camera] Mode Switched to: Panning" << std::endl;
        notification_feed.addNotification("Camera Mode [Panning]");
        m_camera.setCameraMode(CameraMode::PANNING);
    }

    if (key == sf::Keyboard::F3) {
        std::cout << "[Camera] Mode Switched to: Following" << std::endl;
        notification_feed.addNotification("Camera Mode [Following]");
        m_camera.setCameraMode(CameraMode::FOLLOWING);
    }
}

void GameState::handleMouseButtons(const sf::Event& event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        // Handle Camera Panning
        if (event.mouseButton.button == sf::Mouse::Middle) {
            m_camera.setCameraPanning(true);
            m_camera.setLastMousePosition(sf::Mouse::getPosition(*m_context->window));
        }

        if (event.mouseButton.button == sf::Mouse::Left) {
            const sf::Vector2f world_pos = m_context->window->mapPixelToCoords({event.mouseButton.x, event.mouseButton.y} , *m_camera.getCameraView());
            sf::Vector2i grid_pos = tilemap.worldToGrid(world_pos);
            if (tilemap.inBounds(grid_pos.x, grid_pos.y)) {

                // Todo: Maybe move this to the player move code
                auto tile_occupied = tilemap.isTileOccupied({grid_pos.x, grid_pos.y});
                if (tile_occupied != OccupancyType::SOLID_TILE || tile_occupied != OccupancyType::COLLECTABLE) {
                    // Not Solid or a collectable
                    std::cout << "[GameState] Mouse left clicked at: X: " << grid_pos.x << " Y: " << grid_pos.y << std::endl;
                    player.enqueueWaypoint(grid_pos);
                }
            }
        }

        if (event.mouseButton.button == sf::Mouse::Right) {
            sf::Vector2f mouse_pos = m_context->window->mapPixelToCoords(
                sf::Mouse::getPosition(*m_context->window),
                *m_camera.getCameraView()
            );
            if (player.getAmmo() > 0) {
                auto player_pos = sf::Vector2f(
                    player.getSpritePos().x,
                    player.getSpritePos().y - tilemap.getTileSize() / 2.0f
                );
                bullets.push_back(Bullet(player_pos, mouse_pos, m_context));
                player.changeAmmo(-1);
            }
        }
    }

    if (event.type == sf::Event::MouseButtonReleased) {
        // Handle Camera Panning
        if (event.mouseButton.button == sf::Mouse::Middle) {
            m_camera.setCameraPanning(false);
        }
    }
}

void GameState::handleMouseMove(const int x, const int y) {
    if (!m_context || !m_context->window) return;

    // Handle grid hovering
    const sf::Vector2f world_pos = m_context->window->mapPixelToCoords({x, y}, *m_camera.getCameraView());
    sf::Vector2i grid_pos = tilemap.worldToGrid(world_pos);

    if (grid_pos != last_hovered_tile) {

        if (tilemap.inBounds(last_hovered_tile.x, last_hovered_tile.y)) {
            tilemap.setTileHovered(last_hovered_tile.x, last_hovered_tile.y, false);
        }

        if (tilemap.inBounds(grid_pos.x, grid_pos.y)) {
            if (!tilemap.setTileHovered(grid_pos.x, grid_pos.y, true)) {
                m_context->cursor_state = CursorState::NOT_ALLOWED;
            } else {
                m_context->cursor_state = CursorState::POINT;
            }
        }

        last_hovered_tile = grid_pos;
    }

}

void GameState::handleMouseScrolled(float delta) {
    // Handle Camera Zooming
    m_camera.handleZoom(delta);
}
