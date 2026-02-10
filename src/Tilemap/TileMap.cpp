//
// Created by Harry Skerritt on 10/02/2026.
//

#include "TileMap.h"

#include <iostream>

TileMap::TileMap(const int width, const int height) : m_width(width), m_height(height), m_source_tile_size(0) {
    m_grid.resize(width * height);
    m_vertices.setPrimitiveType(sf::Quads);
    m_vertices.resize(width * height * 4);
}

bool TileMap::load_tileset(const std::string &path, float source_size) {
    if (!m_tileset.loadFromFile(path)) {
        std::cerr << "Failed to load tileset from " << path << std::endl;
        return false;
    }

    m_source_tile_size = source_size;
    return true;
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

    // Update data ref
    m_grid[x + y * m_width].background_id = background_id;

    // Update Texture
    sf::Vertex* quad = &m_vertices[(x + y * m_width) * 4];

    const int tiles_per_row = m_tileset.getSize().x / m_source_tile_size;
    const int tu = background_id % tiles_per_row;
    const int tv = background_id / tiles_per_row;

    const float u = tu * m_source_tile_size;
    const float v = tv * m_source_tile_size;

    quad[0].texCoords = sf::Vector2f(u, v);
    quad[1].texCoords = sf::Vector2f(u + m_source_tile_size, v);
    quad[2].texCoords = sf::Vector2f(u + m_source_tile_size, v + m_source_tile_size);
    quad[3].texCoords = sf::Vector2f(u, v + m_source_tile_size);

    // Update Position
    const float px = x * TILE_SIZE;
    const float py = y * TILE_SIZE;

    quad[0].position = sf::Vector2f(px, py);
    quad[1].position = sf::Vector2f(px + TILE_SIZE, py);
    quad[2].position = sf::Vector2f(px + TILE_SIZE, py + TILE_SIZE);
    quad[3].position = sf::Vector2f(px, py + TILE_SIZE);
}


sf::Vector2i TileMap::worldToGrid(const sf::Vector2f world_pos) {
    return sf::Vector2i(
        static_cast<int>(world_pos.x / TILE_SIZE),
        static_cast<int>(world_pos.y / TILE_SIZE)
    );
}


void TileMap::render_grid(sf::RenderTarget& target, sf::RenderStates states) const {
    states.texture = &m_tileset;
    target.draw(m_vertices, states);
}




