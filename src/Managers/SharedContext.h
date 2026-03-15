//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef CONTEXT_H
#define CONTEXT_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../GameObjects/Cursor/Cursor.h"
#include "FontManager/FontManager.h"
#include "ShaderManager/ShaderManager.h"
#include "StateManager/StateManager.h"

enum class CursorState; // Forward Dec


class TextureManager;

struct SharedContext {
    sf::RenderWindow* window = nullptr;
    TextureManager* textures = nullptr;
    FontManager* fonts = nullptr;
    ShaderManager* shaders = nullptr;
    StateManager* state_manager = nullptr;

    sf::Vector2i tilemap_size;

    CursorState cursor_state = static_cast<CursorState>(0);
};



#endif //CONTEXT_H
