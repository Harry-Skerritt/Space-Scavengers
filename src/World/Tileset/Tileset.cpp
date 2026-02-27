//
// Created by Harry Skerritt on 27/02/2026.
//

#include "Tileset.h"


bool Tileset::loadTexture(const std::string &file_path, const sf::Vector2u size) {
    if (!m_texture.loadFromFile(file_path)) return false;

    m_tile_size.x = static_cast<int>(size.x);
    m_tile_size.y = static_cast<int>(size.y);

    m_tiles_per_row = m_texture.getSize().x / m_tile_size.x;
    return true;
}

void Tileset::setTexture(const sf::Texture *texture, sf::Vector2u size) {
    m_texture = *texture;

    m_tile_size.x = static_cast<int>(size.x);
    m_tile_size.y = static_cast<int>(size.y);

    m_tiles_per_row = m_texture.getSize().x / m_tile_size.x;
}

sf::IntRect Tileset::getTileRect(const int index) const {
    if (index < 0) return {0, 0, 0, 0};

    int tile_x = static_cast<int>((index % m_tiles_per_row)) * m_tile_size.x;
    int tile_y = static_cast<int>((index / m_tiles_per_row)) * m_tile_size.y;

    return {tile_x, tile_y, m_tile_size.x, m_tile_size.y};
}



