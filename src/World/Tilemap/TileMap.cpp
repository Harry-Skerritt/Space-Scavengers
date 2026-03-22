//
// Created by Harry Skerritt on 10/02/2026.
//

#include "TileMap.h"

#include <iostream>

#include "../../GameObjects/Player/Player.h"
#include "../../Managers/EnemyManager/EnemyManager.h"
#include "../../Managers/SharedContext.h"
#include "../../Managers/CollectableManager/CollectableManager.h"

TileMap::TileMap(const int width, const int height) : m_width(width), m_height(height) {
    m_grid.resize(width * height);

    m_background_verts.setPrimitiveType(sf::Quads);
    m_background_verts.resize(width * height * 4);

    m_foreground_verts.setPrimitiveType(sf::Quads);
    m_foreground_verts.resize(width * height * 4);
}

bool TileMap::setTileset(Tileset &tileset, const TileLayer layer) {
    if (layer == TileLayer::BACKGROUND) {
        m_background_tileset = &tileset;
    } else if (layer == TileLayer::FOREGROUND) {
        m_foreground_tileset = &tileset;
    } else {
        return false;
    }

    return true;
}


bool TileMap::inBounds(const int x, const int y) const {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height)
        return false;
    return true;
}


Tile *TileMap::getTile(const int x, const int y) {
    if (inBounds(x, y)) {
        return &m_grid[x + y * m_width];
    }
    return nullptr;
}

void TileMap::setTile(const int x, const int y, const SimpleTile simple_tile, const TileLayer layer) {
    if (!inBounds(x, y)) return;
    is_dirty = true;

    // Map total size
    float half_width = (static_cast<float>(m_width) * TILE_SIZE) / 2.0f;
    float half_height = (static_cast<float>(m_height) * TILE_SIZE) / 2.0f;

    // Update data ref
    int index = x + y * m_width;
    m_grid[index].x = x;
    m_grid[index].y = y;
    m_grid[index].is_solid = simple_tile.is_solid;

    if (layer == TileLayer::BACKGROUND) {
        m_grid[index].bg_texture_id = simple_tile.bg_texture_id;
    } else if (simple_tile.hasForeground()){
        m_grid[index].fg_texture_id = simple_tile.fg_texture_id;
    } else {
        m_grid[index].fg_texture_id = -1;
    }


    // Select the correct array and tiles


    sf::VertexArray& target_verts = (layer == TileLayer::BACKGROUND) ? m_background_verts : m_foreground_verts;

    Tileset* target_tiles = (layer == TileLayer::BACKGROUND) ? m_background_tileset : m_foreground_tileset;
    if (!target_tiles) return;

    // Update Texture
    sf::Vertex* quad = &target_verts[index * 4];
    const sf::IntRect texture_rect = target_tiles->getTileRect(
        (layer == TileLayer::BACKGROUND) ? simple_tile.bg_texture_id : simple_tile.fg_texture_id);
    const auto texture_rect_f = static_cast<sf::FloatRect>(texture_rect); // Check auto is allowed

    quad[0].texCoords = sf::Vector2f(texture_rect_f.left, texture_rect_f.top);
    quad[1].texCoords = sf::Vector2f(texture_rect_f.left + texture_rect_f.width, texture_rect_f.top);
    quad[2].texCoords = sf::Vector2f(texture_rect_f.left + texture_rect_f.width, texture_rect_f.top + texture_rect_f.height);
    quad[3].texCoords = sf::Vector2f(texture_rect_f.left, texture_rect_f.top + texture_rect_f.height);

    // Update Position
    const float px = (static_cast<float>(x) * TILE_SIZE) - half_width;
    const float py = (static_cast<float>(y) * TILE_SIZE) - half_height;

    quad[0].position = sf::Vector2f(px, py);
    quad[1].position = sf::Vector2f(px + TILE_SIZE, py);
    quad[2].position = sf::Vector2f(px + TILE_SIZE, py + TILE_SIZE);
    quad[3].position = sf::Vector2f(px, py + TILE_SIZE);
}

void TileMap::setWorldSize(sf::Vector2i world_size) {
    m_width = world_size.x;
    m_height = world_size.y;

    m_grid.resize(m_width * m_height);

    m_background_verts.setPrimitiveType(sf::Quads);
    m_background_verts.resize(m_width * m_height * 4);

    m_foreground_verts.setPrimitiveType(sf::Quads);
    m_foreground_verts.resize(m_width * m_height * 4);
}


std::vector<Tile*> TileMap::getNavMap() {
    std::vector<Tile*> traversable_nodes;
    traversable_nodes.reserve(m_width * m_height);

    for (int x = 1; x < m_width - 1; x++) {
        for (int y = 1; y < m_height - 1; y++) {
            if (Tile *tile = getTile(x, y); tile && !tile->is_solid) {
                traversable_nodes.push_back(tile);
            }
        }
    }

    is_dirty = false;
    return traversable_nodes;
}

std::vector<Tile*> TileMap::getNeighbours(const int x, const int y) {
    std::vector<Tile*> neighbours;

    sf::Vector2i directions[] = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1}
    };

    const Tile* start_tile = getTile(x, y);

    for (const auto& dir : directions) {
        if (start_tile == nullptr) return neighbours;

        const int nx = start_tile->x + dir.x;
        const int ny = start_tile->y + dir.y;

        if (Tile* neighbor = getTile(nx, ny)) {
            if (!neighbor->is_solid) {
                neighbours.push_back(neighbor);
            }
        }
    }

    return neighbours;
}

// Return 'true' if the tile is allowed and 'false' if not
bool TileMap::setTileHovered(const int x, const int y, const bool hovered) {
    if (!inBounds(x, y)) return false;

    const int index = (x + y * m_width) * 4;

    bool is_allowed = true;

    sf::Color hover_colour = sf::Color(255, 255, 255, 255);;
    if (hovered && getTile(x, y)->is_solid) {
        hover_colour = sf::Color(255, 128, 128, 255);
        is_allowed = false;
    } else if (hovered) {
        hover_colour =  sf::Color(200, 200, 200, 255);
        is_allowed = true;
    }

    for (int i = 0; i < 4; ++i) {
        m_background_verts[index + i].color = hover_colour;
        m_foreground_verts[index + i].color = hover_colour;
    }

    m_grid[x + y * m_width].is_hovered = hovered;
    return is_allowed;
}



sf::Vector2i TileMap::worldToGrid(const sf::Vector2f world_pos) const {
    const float half_width = (static_cast<float>(m_width) * TILE_SIZE) / 2.0f;
    const float half_height = (static_cast<float>(m_height) * TILE_SIZE) / 2.0f;

    int x = static_cast<int>((world_pos.x + half_width) / TILE_SIZE);
    int y = static_cast<int>((world_pos.y + half_height) / TILE_SIZE);

    return { x, y };
}

sf::Vector2f TileMap::gridToWorld(sf::Vector2i grid_pos) const {
    const float half_width = (static_cast<float>(m_width) * TILE_SIZE) / 2.0f;
    const float half_height = (static_cast<float>(m_height) * TILE_SIZE) / 2.0f;

    float world_x = (static_cast<float>(grid_pos.x) * TILE_SIZE) - half_width;
    float world_y = (static_cast<float>(grid_pos.y) * TILE_SIZE) - half_height;

    world_x += TILE_SIZE / 2.0f;
    world_y += TILE_SIZE / 2.0f;

    return { world_x, world_y };
}


void TileMap::renderGrid(sf::RenderTarget& target, sf::RenderStates states) const {
    if (m_background_tileset) {
        states.texture = m_background_tileset->getTexture();
        target.draw(m_background_verts, states);
    }

    if (m_foreground_tileset) {
        states.texture = m_foreground_tileset->getTexture();
        target.draw(m_foreground_verts, states);
    }
}

// --- Occupancy Map ---
void TileMap::initOccupancyMap() {
    // Make the map with every tile not occupied
    m_occupancy_map.assign(m_width * m_height, OccupancyType::UNOCCUPIED);
}

void TileMap::updateOccupancyMap(const SharedContext* context) {
    std::fill(m_occupancy_map.begin(), m_occupancy_map.end(), OccupancyType::UNOCCUPIED);

    auto markOccupied = [&](const sf::Vector2i pos, OccupancyType occupied) {
        if (pos.x >= 0 && pos.x < m_width && pos.y >= 0 && pos.y < m_height) {
            m_occupancy_map[pos.x + pos.y * m_width] = occupied;
        }
    };

    // Mark Player as occupied
    markOccupied(context->player->getGridPos(), OccupancyType::PLAYER);

    // Mark Enemies as occupied
    for (const auto& enemy : context->enemy_manager->getPool()) {
        if (enemy.object && enemy.type != EnemyType::UNKNOWN) {
            markOccupied(enemy.object->getGridPos(), OccupancyType::ENEMY);
            markOccupied(enemy.object->getNextGridPos(), OccupancyType::ENEMY);
        }
    }

    // Mark Collectables as occupied
    for (const auto& item : context->collectable_manager->getPool()) {
        if (item.object && item.type != CollectableTypes::UNKNOWN) {
            markOccupied(item.object->getGridPos(), OccupancyType::COLLECTABLE);
        }
    }

    // Mark solid tiles as occupied
    for (const auto& tile : m_grid) {
        if (tile.is_solid) {
            markOccupied({tile.x, tile.y}, OccupancyType::SOLID_TILE);
        }
    }
}

void TileMap::debugPrintOccupancy() const {
    std::cout << "\n--- Occupancy Map Debug ---\n";
    for (int y = 0; y < m_height; y++) {
        for (int x = 0; x < m_width; x++) {
            OccupancyType type = m_occupancy_map[x + y * m_width];

            char symbol = '.';
            if (type == OccupancyType::PLAYER)       symbol = 'P';
            else if (type == OccupancyType::ENEMY)    symbol = 'E';
            else if (type == OccupancyType::SOLID_TILE) symbol = '#';
            else if (type == OccupancyType::COLLECTABLE) symbol = 'C';

            std::cout << symbol << " ";
        }
        std::cout << "\n";
    }
}

OccupancyType TileMap::isTileOccupied(const sf::Vector2i pos) const {
    if (pos.x < 0 || pos.x >= m_width || pos.y < 0 || pos.y >= m_height) {
        return OccupancyType::OUT_OF_BOUNDS;
    }

    return m_occupancy_map[pos.x + (pos.y * m_width)];
}

int TileMap::countEnemiesInRadius(const sf::Vector2i centre, const int radius) const {
    int enemy_count = 0;
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (std::abs(x) + std::abs(y) <= radius) {
                sf::Vector2i target(centre.x + x, centre.y + y);

                if (inBounds(target.x, target.y)) {
                    if (isTileOccupied(target) == OccupancyType::ENEMY) {
                        enemy_count++;
                    }
                }
            }
        }
    }

    return enemy_count;
}


// --- Static ---
sf::Vector2i TileMap::mapWorldToGrid(const sf::Vector2f world_pos, const sf::Vector2i map_size) {
    const float half_width = (static_cast<float>(map_size.x) * TILE_SIZE) / 2.0f;
    const float half_height = (static_cast<float>(map_size.y) * TILE_SIZE) / 2.0f;

    int x = static_cast<int>((world_pos.x + half_width) / TILE_SIZE);
    int y = static_cast<int>((world_pos.y + half_height) / TILE_SIZE);

    return { x, y };
}

sf::Vector2f TileMap::mapGridToWorld(const sf::Vector2i grid_pos, const sf::Vector2i map_size) {
    const float half_width = (static_cast<float>(map_size.x) * TILE_SIZE) / 2.0f;
    const float half_height = (static_cast<float>(map_size.y) * TILE_SIZE) / 2.0f;

    float world_x = (static_cast<float>(grid_pos.x) * TILE_SIZE) - half_width;
    float world_y = (static_cast<float>(grid_pos.y) * TILE_SIZE) - half_height + (TILE_SIZE / 2.0f);

    world_x += TILE_SIZE / 2.0f;
    world_y += TILE_SIZE / 2.0f;

    return { world_x, world_y };
}




