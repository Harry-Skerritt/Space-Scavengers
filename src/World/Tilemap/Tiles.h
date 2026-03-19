//
// Created by Harry on 12/03/2026.
//

#ifndef TOPDOWNSFML_TILES_H
#define TOPDOWNSFML_TILES_H
#pragma once

enum class BiomeType; // Forward dec

enum class TileLayer {
    BACKGROUND,
    FOREGROUND,
};


struct Tile {
    BiomeType biome_type;

    int x;
    int y;

    int bg_texture_id = -1;
    int fg_texture_id = -1;

    bool is_solid = false;
    bool is_hovered = false;

    bool hasForeground() const { return fg_texture_id != -1; }
};

struct SimpleTile {
    int bg_texture_id = -1;
    int fg_texture_id = -1;

    bool is_solid = false;
    bool hasForeground() const { return fg_texture_id != -1; }
};

#endif //TOPDOWNSFML_TILES_H