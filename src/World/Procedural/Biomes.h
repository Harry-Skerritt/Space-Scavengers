//
// Created by Harry on 12/03/2026.
//

#ifndef TOPDOWNSFML_BIOMES_H
#define TOPDOWNSFML_BIOMES_H
#pragma once

#include <vector>
#include <string>

#include "../Tilemap/Tiles.h"

// --- Collectable Spawning ---
enum class CollectableTypes {
    OXYGEN,
    HEALTH,
    SHIP_PARTS,
    AMMO,
};

struct CollectableSpawn {
    CollectableTypes type;
    float spawn_chance;
};

// --- Biomes ---
enum class BiomeType {
    LANDING_ZONE,
    INNER_MOON,
    OUTER_MOON,
    MOON_CRUST,
    OUTER_SPACE,
};



struct Biome {
    std::string biome_name;
    BiomeType biome_type;

    int radius_from_centre;

    SimpleTile main_tile;
    SimpleTile secondary_tile;

    std::vector<SimpleTile> main_tile_variants;
    std::vector<SimpleTile> secondary_tile_variants;

    std::vector<CollectableSpawn> allowed_collectables;
    bool can_enemies_spawn;
    float enemy_spawn_chance;
};

// 0, 25
inline Biome landing_biome = {
    "Landing-Zone",
    BiomeType::LANDING_ZONE,
    15,
    {
        0,
        -1,
        false,
    },
    {
        1,
        -1,
        true,
    },
    {},
    {},
    {},
    false,
    0.0f,
};

// 109, 126
inline Biome inner_moon_biome = {
    "Inner-Moon",
    BiomeType::INNER_MOON,
    40,
    {
        2,
        -1,
        false
    },
    {
        3,
        -1,
        true
    },
    {},
    {},
    {
        { CollectableTypes::OXYGEN, 1.0f},
        { CollectableTypes::SHIP_PARTS, 0.2f }
    },
    true,
    0.15f,
};

// 62, 65
inline Biome outer_moon_biome = {
    "Outer-Moon",
    BiomeType::OUTER_MOON,
    60,
    {
        4,
        -1,
        false
    },
    {
        5,
        -1,
        true,
    },
    {},
    {},
    {
        { CollectableTypes::OXYGEN, 0.8f },
        { CollectableTypes::HEALTH, 0.4f },
        { CollectableTypes::SHIP_PARTS, 0.3f},
        { CollectableTypes::AMMO, 0.5f}
    },
    true,
    0.25f,
};


// 62, 65
inline Biome moon_crust_biome = {
    "Moon-Crust",
    BiomeType::MOON_CRUST,
    70,
    {
        6,
        -1,
        false
    },
    {
        6,
        -1,
        false,
    },
    {},
    {},
    {
        { CollectableTypes::OXYGEN, 0.2f },
        { CollectableTypes::HEALTH, 0.6f },
        { CollectableTypes::SHIP_PARTS, 1.0f },
        { CollectableTypes::AMMO, 1.2f }
    },
    true,
    0.1f,
};

// 62 65
inline Biome outer_space_biome = {
    "Outer-Space",
    BiomeType::OUTER_SPACE,
    120,
    {
        7,
        -1,
        true
        },
    {
        7,
        -1,
        true,
        },
    {},
    {},
    {},
    false,
    0.0f,
};



// 62 65
inline std::vector<Biome> biome_registry = {
    landing_biome, inner_moon_biome, outer_moon_biome, moon_crust_biome, outer_space_biome
};

#endif //TOPDOWNSFML_BIOMES_H