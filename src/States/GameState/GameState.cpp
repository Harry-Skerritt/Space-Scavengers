//
// Created by Harry Skerritt on 27/02/2026.
//

#include "GameState.h"

#include "../../Managers/SaveManager/SaveManager.h"
#include "../../Managers/TextureManager/TextureManager.h"

GameState::GameState(SharedContext* context) :
    m_context(context),
    tilemap(context->tilemap_size.x, context->tilemap_size.y),
    player(context, &tilemap),
    generator(&tilemap)
{
    main_tileset.setTexture(
        m_context->textures->getTexture("main-tileset"),{ 16, 16 });
    tilemap.setTileset(main_tileset, TileLayer::Background);

    // Window
    const auto window_size = static_cast<sf::Vector2f>(m_context->window->getSize());
    GameState::handleResize(window_size.x, window_size.y);

    // World Generator
    generator.setFillPercent(0.55f);
    generator.generateMap();

    // std::nullopt, 2144633203

    std::cout << "[GameState] Fetched seed: " << generator.getWorldSeed() << std::endl;

    // Player
    player.init();

    // Camera
    m_camera.setCameraMaxZoom(6.0f);
    m_camera.setCameraMinZoom(0.9f);
    m_camera.setFollowTarget(&player);
    m_camera.setCameraMode(CameraMode::Following);


    // Create Initial Save
    SaveManager::getInstance().setSaveDirectory("../Data/Saves/");
    SaveData init_save_data = {
        tilemap.getWidth(),
        tilemap.getHeight(),
        generator.getWorldSeed(),

        m_camera.getCameraMode(),
        m_camera.getCameraZoom(),

        player.getGridPos().x,
        player.getGridPos().y,

        0,
        {}
    };

    SaveManager::getInstance().saveGame(SaveManager::getInstance().getSaveFileName(), init_save_data);
}


void GameState::update(float dt) {
    player.update(dt);

    // Camera
    const auto window = m_context->window;
    m_camera.updateMovement(window);
}

void GameState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());
    tilemap.renderGrid(window, sf::RenderStates::Default);

    window.draw(player);
}

// --- Save ---
void GameState::loadSavedGame(const std::string &path) {
    auto loaded_data = SaveManager::getInstance().loadGame(path);
    if (!loaded_data.has_value()) return;

    auto data = loaded_data.value();

    // Todo: Handle world size
    generator.generateMap(std::nullopt, data.world_seed);
    player.setGridPos({ data.player_x, data.player_y });
    m_camera.setCameraMode(data.camera_mode);
    m_camera.setCameraZoom(data.camera_zoom);
}


// --- Event Handlers ---
void GameState::handleResize(const float width, const float height) {
   m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
}

void GameState::handleKey(sf::Keyboard::Key key, float dt) {
    if (key == sf::Keyboard::R) generator.generateMap();

    if (key == sf::Keyboard::S) {
        SaveData init_save_data = {
            tilemap.getWidth(),
            tilemap.getHeight(),
            generator.getWorldSeed(),

            m_camera.getCameraMode(),
            m_camera.getCameraZoom(),

            player.getGridPos().x,
            player.getGridPos().y,

            0,
            {}
        };

        SaveManager::getInstance().saveGame(SaveManager::getInstance().getSaveFileName(), init_save_data);
    }

    if (key == sf::Keyboard::L) {
        loadSavedGame("save-13-03-26-141443.json");
    }

    if (key == sf::Keyboard::F1) {
        std::cout << "[Camera] Mode Switched to: Static" << std::endl;
        m_camera.setCameraMode(CameraMode::Static);
    }

    if (key == sf::Keyboard::F2) {
        std::cout << "[Camera] Mode Switched to: Panning" << std::endl;
        m_camera.setCameraMode(CameraMode::Panning);
    }

    if (key == sf::Keyboard::F3) {
        std::cout << "[Camera] Mode Switched to: Following" << std::endl;
        m_camera.setCameraMode(CameraMode::Following);
    }
}

// Mouse Events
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
                if (!tilemap.getTile(grid_pos.x, grid_pos.y)->is_solid) {
                    // Not Solid
                    std::cout << "[GameState] Mouse left clicked at: X: " << grid_pos.x << " Y: " << grid_pos.y << std::endl;
                    player.enqueueWaypoint(grid_pos);
                }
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
            tilemap.setTileHovered(grid_pos.x, grid_pos.y, true);
        }

        last_hovered_tile = grid_pos;
    }

}

void GameState::handleMouseScrolled(float delta) {
    // Handle Camera Zooming
    m_camera.handleZoom(delta);
}
