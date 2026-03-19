//
// Created by Harry on 12/03/2026.
//

#ifndef TOPDOWNSFML_BIOMES_H
#define TOPDOWNSFML_BIOMES_H
#pragma once

#include <vector>
#include <string>

#include "../Tilemap/Tiles.h"


enum class BiomeType {
    GRASS,
    STONE,
    OTHER,
};

struct Biome {
    std::string biome_name;
    BiomeType biome_type;

    int radius_from_centre;

    SimpleTile main_tile;
    SimpleTile secondary_tile;

    std::vector<SimpleTile> main_tile_variants;
    std::vector<SimpleTile> secondary_tile_variants;
};

inline Biome grass_biome = {
    "Grass",
    BiomeType::GRASS,
    20,
    {
        0,
        -1,
        false,
    },
    {
        25,
        -1,
        true,
    },
    {},
    {},
};

inline Biome stone_biome = {
    "Stone",
    BiomeType::STONE,
    40,
    {
    109,
    -1,
    false
    },
    {
    126,
    -1,
    true
    },
    {},
    {}
};

inline Biome other_biome = {
    "Other",
    BiomeType::OTHER,
    60,
    {
    62,
    -1,
    false
    },
    {
    65,
    -1,
    true,
    },
    {},
    {},
};

// 62 65
inline std::vector<Biome> biome_registry = {
    grass_biome, stone_biome, other_biome
};

#endif //TOPDOWNSFML_BIOMES_H