//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef CONTEXT_H
#define CONTEXT_H
#pragma once

#include <SFML/Graphics.hpp>

class TextureManager;

struct SharedContext {
    sf::RenderWindow* window = nullptr;
    TextureManager* textures = nullptr;

    sf::Vector2i tilemap_size;
};



#endif //CONTEXT_H
