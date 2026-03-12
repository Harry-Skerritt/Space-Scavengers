//
// Created by Harry Skerritt on 27/02/2026.
//

#include "GameState.h"

#include "../../Managers/TextureManager/TextureManager.h"

GameState::GameState(SharedContext* context)
    : m_context(context), tilemap(context->tilemap_size.x, context->tilemap_size.y), player(context, &tilemap)
{
    main_tileset.setTexture(
        m_context->textures->getTexture("main-tileset"),{ 16, 16 });
    tilemap.setTileset(main_tileset, TileLayer::Background);

    // Camera Init
    auto window_size = static_cast<sf::Vector2f>(m_context->window->getSize());
    GameState::handleResize(window_size.x, window_size.y);


    // World Generator
    generator.setTilemap(&tilemap);
    generator.setTiles({
        0,
        false,
        TileLayer::Background
    }, {
        25,
        true,
        TileLayer::Background
    });
    generator.setFillPercent(0.55f);
    generator.runGeneration(10);
    generator.addBiomes();

    // Player
    player.init();
}


void GameState::update(float dt) {
    // Camera Panning
    const auto window = m_context->window;
    if (is_camera_panning) {
        const sf::Vector2i current_mouse_pos = sf::Mouse::getPosition(*window);
        const sf::Vector2f delta = window->mapPixelToCoords(last_mouse_pos, m_camera) -
                             window->mapPixelToCoords(current_mouse_pos, m_camera);

        m_camera.move(delta);
        last_mouse_pos = current_mouse_pos;
    }

    player.update(dt);
}

void GameState::render(sf::RenderWindow &window) {
    window.setView(m_camera);
    tilemap.renderGrid(window, sf::RenderStates::Default);

    window.draw(player);
}

// --- Event Handlers ---
void GameState::handleResize(const float width, const float height) {
    m_camera.setSize(width, height);
    m_camera.setCenter(width / 2.f, height / 2.f);
}

void GameState::handleKey(sf::Keyboard::Key key, float dt) {
    if (key == sf::Keyboard::R) generator.runGeneration(10);
}

// Mouse Events
void GameState::handleMouseButtons(const sf::Event& event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        // Handle Camera Panning
        if (event.mouseButton.button == sf::Mouse::Middle) {
            is_camera_panning = true;
            last_mouse_pos = sf::Mouse::getPosition(*m_context->window);
        }

        if (event.mouseButton.button == sf::Mouse::Left) {
            const sf::Vector2f world_pos = m_context->window->mapPixelToCoords({event.mouseButton.x, event.mouseButton.y} , m_camera);
            sf::Vector2i grid_pos = tilemap.worldToGrid(world_pos);
            if (tilemap.inBounds(grid_pos.x, grid_pos.y)) {
                if (!tilemap.getTile(grid_pos.x, grid_pos.y)->is_solid) {
                    // Not Solid
                    std::cout << "Mouse left clicked at: X: " << grid_pos.x << " Y: " << grid_pos.y << std::endl;
                    player.enqueueWaypoint(grid_pos);
                }
            }

        }
    }

    if (event.type == sf::Event::MouseButtonReleased) {
        // Handle Camera Panning
        if (event.mouseButton.button == sf::Mouse::Middle) {
            is_camera_panning = false;
        }
    }
}

void GameState::handleMouseMove(const int x, const int y) {
    if (!m_context || !m_context->window) return;

    // Handle grid hovering
    const sf::Vector2f world_pos = m_context->window->mapPixelToCoords({x, y}, m_camera);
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
    if (delta > 0) {
        m_camera.zoom(0.9f);
    } else if (delta < 0) {
        m_camera.zoom(1.1f);
    }
}
