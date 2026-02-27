//
// Created by Harry Skerritt on 10/02/2026.
//

#include "TileMap.h"

#include <iostream>

TileMap::TileMap(const int width, const int height) : m_width(width), m_height(height) {
    m_grid.resize(width * height);

    m_background_verts.setPrimitiveType(sf::Quads);
    m_background_verts.resize(width * height * 4);

    m_foreground_verts.setPrimitiveType(sf::Quads);
    m_foreground_verts.resize(width * height * 4);
}

bool TileMap::setTileset(Tileset &tileset, const TileLayer layer) {
    if (layer == TileLayer::Background) {
        m_background_tileset = &tileset;
    } else if (layer == TileLayer::Foreground) {
        m_foreground_tileset = &tileset;
    } else {
        return false;
    }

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

void TileMap::setTile(const int x, const int y, const int tile_id, TileLayer layer) {
    if (!in_bounds(x, y)) return;

    // Update data ref
    int index = x + y * m_width;
    if (layer == TileLayer::Background) {
        m_grid[index].background_id = tile_id;
    } else {
        m_grid[index].foreground_id = tile_id;
    }

    // Select the correct array and tiles
    sf::VertexArray& target_verts = (layer == TileLayer::Background) ? m_background_verts : m_foreground_verts;

    Tileset* target_tiles = (layer == TileLayer::Background) ? m_background_tileset : m_foreground_tileset;
    if (!target_tiles) return;

    // Update Texture
    sf::Vertex* quad = &target_verts[index * 4];
    const sf::IntRect texture_rect = target_tiles->getTileRect(tile_id);
    const auto texture_rect_f = static_cast<sf::FloatRect>(texture_rect); // Check auto is allowed

    quad[0].texCoords = sf::Vector2f(texture_rect_f.left, texture_rect_f.top);
    quad[1].texCoords = sf::Vector2f(texture_rect_f.left + texture_rect_f.width, texture_rect_f.top);
    quad[2].texCoords = sf::Vector2f(texture_rect_f.left + texture_rect_f.width, texture_rect_f.top + texture_rect_f.height);
    quad[3].texCoords = sf::Vector2f(texture_rect_f.left, texture_rect_f.top + texture_rect_f.height);

    // Update Position
    const float px = static_cast<float>(x) * 32.0f;
    const float py = static_cast<float>(y) * 32.0f;

    quad[0].position = sf::Vector2f(px, py);
    quad[1].position = sf::Vector2f(px + 32.0f, py);
    quad[2].position = sf::Vector2f(px + 32.0f, py + 32.0f);
    quad[3].position = sf::Vector2f(px, py + 32.0f);
}


sf::Vector2i TileMap::worldToGrid(const sf::Vector2f world_pos) {
    return {
        static_cast<int>(world_pos.x / TILE_SIZE),
        static_cast<int>(world_pos.y / TILE_SIZE)
    };
}


void TileMap::render_grid(sf::RenderTarget& target, sf::RenderStates states) const {
    sf::RectangleShape test(sf::Vector2f(200.f, 200.f));
    test.setFillColor(sf::Color::White);
    test.setPosition(20.f, 20.f);
    target.draw(test);

    if (m_background_tileset) {
        states.texture = m_background_tileset->getTexture();
        //states.texture = nullptr;
        target.draw(m_background_verts, states);
    }

    /*
    if (m_foreground_tileset) {
        states.texture = m_foreground_tileset->getTexture();
        target.draw(m_foreground_verts, states);
    }
    */
}




