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
    Grass,
    Stone,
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
    BiomeType::Grass,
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
    BiomeType::Stone,
    40,
    {
    101,
    -1,
    false
    },
    {
    119,
    -1,
    true
    },
    {},
    {}
};

inline std::vector<Biome> biome_registry = {
    grass_biome, stone_biome
};

#endif //TOPDOWNSFML_BIOMES_H