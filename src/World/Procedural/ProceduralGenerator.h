//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef PROCEDURALGENERATOR_H
#define PROCEDURALGENERATOR_H
#pragma once

#include <optional>

#include "../Tilemap/TileMap.h"
#include "Biomes.h"

// Implementing a Cellular Automata based off this:
// https://bronsonzgeb.com/index.php/2022/01/30/procedural-generation-with-cellular-automata/

class ProceduralGenerator {
// Funcs
public:
    explicit ProceduralGenerator(TileMap* tilemap);

    void setFillPercent(float fill_percent);
    void generateMap(std::optional<int> iteration_count = std::nullopt, std::optional<long> world_seed = std::nullopt);

    [[nodiscard]] long getWorldSeed() const { return m_current_seed; }

private:
    // Cellular Automata
    void generateCA(int iterations, std::optional<long> world_seed = std::nullopt);
    void smooth(int iterations);
    [[nodiscard]] int countNeighbours(int x, int y) const;

    // Biomes
    [[nodiscard]] bool isInRadius(int x, int y, int r) const;
    [[nodiscard]] Biome* getBiomeAt(int x, int y) const;



//Vars
private:
    // Cellular Automata
    float m_fill_percent = 0;
    TileMap* m_tilemap = nullptr;
    int m_width = 0, m_height = 0;

    std::vector<int> m_ca_map;

    long m_current_seed;
};



#endif //PROCEDURALGENERATOR_H
