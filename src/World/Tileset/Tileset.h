//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef TILESET_H
#define TILESET_H
#pragma once

#include <SFML/Graphics.hpp>

class Tileset {
// Funcs
public:
    bool loadTexture(const std::string& file_path, sf::Vector2u size);
    void setTexture(const sf::Texture* texture, sf::Vector2u size);
    sf::IntRect getTileRect(int index) const;

    const sf::Texture* getTexture() const { return &m_texture; }

// Vars
private:
    sf::Texture m_texture;
    sf::Vector2i m_tile_size;
    unsigned int m_tiles_per_row = 0;
};



#endif //TILESET_H
