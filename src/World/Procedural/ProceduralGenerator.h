//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef PROCEDURALGENERATOR_H
#define PROCEDURALGENERATOR_H
#pragma once
#include "../Tilemap/TileMap.h"


struct Biome {
    int biome_id;
    int distance_from_centre;
    Tile tile_1;
};

// Implementing a Cellular Automata based off this:
// https://bronsonzgeb.com/index.php/2022/01/30/procedural-generation-with-cellular-automata/

class ProceduralGenerator {

public:
    // Cellular Automata
    void setFillPercent(float fill_percent);
    void setTilemap(TileMap* tilemap);
    void setTiles(Tile tile_1, Tile tile_2);

    void runGeneration(int iterations) const;

    void smooth(int iterations) const;
    [[nodiscard]] int countNeighbours(int x, int y, int target_tile_id) const;

    // Biomes
    void addBiomes();

    bool isInRadius(int x, int y, int r) const;

private:
    // Cellular Automata
    float m_fill_percent = 0;
    TileMap* m_tilemap = nullptr;
    int m_width = 0, m_height = 0;
    Tile m_tile_1 = {};
    Tile m_tile_2 = {};

    // Biomes
    Biome m_biome_1 = { 0, 30, 109 };
    Biome m_biome_2 = { 1, 40, 95 };
    Biome m_biome_3 = { 2, 50, 111 };

    std::vector<Biome> m_biomes = { m_biome_1, m_biome_2, m_biome_3};


};



#endif //PROCEDURALGENERATOR_H
