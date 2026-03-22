//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef CONTEXT_H
#define CONTEXT_H
#pragma once

#include <SFML/Graphics.hpp>

#include "FontManager/FontManager.h"
#include "ShaderManager/ShaderManager.h"
#include "StateManager/StateManager.h"
#include "../GameObjects/Cursor/Cursor.h"
#include "AudioManager/AudioManager.h"


enum class CursorState;     // Forward Dec
class TextureManager;       // Forward Dec
class EnemyManager;         // Forward Dec
class CollectableManager;   // Forward Dec
class Player;               // Forward Dec

struct SharedContext {
    // Managers
    TextureManager* textures = nullptr;
    FontManager* fonts = nullptr;
    ShaderManager* shaders = nullptr;
    StateManager* state_manager = nullptr;
    EnemyManager* enemy_manager = nullptr;
    CollectableManager* collectable_manager = nullptr;
    AudioManager* audio_manager = nullptr;

    // Player
    Player* player = nullptr;
    bool player_hit_by_bullet = false;
    bool player_hit_by_martian = false;
    int total_ship_parts = 10;

    // Tile Map
    sf::Vector2i tilemap_size;
    TileMap* tilemap = nullptr;

    // Other Data
    sf::RenderWindow* window = nullptr;
    CursorState cursor_state = static_cast<CursorState>(0);
    bool debug_mode = false;

    // Save System
    std::string file_to_load = "";
    bool save_requested = false;
    bool save_and_quit_requested = false;

    // Death
    std::string death_message = "";
    bool respawn_requested = false;
};



#endif //CONTEXT_H
