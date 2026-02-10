//
// Created by Harry Skerritt on 10/02/2026.
//

#include "TileMap.h"

TileMap::TileMap(const int width, const int height) : m_width(width), m_height(height) {
    m_grid.resize(width * height);
}

bool TileMap::in_bounds(const int x, const int y) const {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height)
        return false;
    return true;
}


TileData *TileMap::getTile(const int x, const int y) {
    if (in_bounds(x, y)) {
        return &m_grid[x + y * m_width];
    }
    return nullptr;
}

void TileMap::setTile(const int x, const int y, const int background_id) {
    if (!in_bounds(x, y)) return;
    m_grid[x + y * m_width].background_id = background_id;
}


sf::Vector2i TileMap::worldToGrid(const sf::Vector2f world_pos) const {
    return sf::Vector2i(
        static_cast<int>(world_pos.x / TILE_SIZE),
        static_cast<int>(world_pos.y / TILE_SIZE)
    );
}



