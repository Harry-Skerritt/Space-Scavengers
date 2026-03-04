//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef PROCEDURALGENERATOR_H
#define PROCEDURALGENERATOR_H
#pragma once
#include "../Tilemap/TileMap.h"


// Implementing a Cellular Automata based off this:
// https://bronsonzgeb.com/index.php/2022/01/30/procedural-generation-with-cellular-automata/

class ProceduralGenerator {

public:
    void setFillPercent(float fill_percent);
    void setTilemap(TileMap* tilemap);
    void setTiles(Tile tile_1, Tile tile_2);

    void runGeneration(int iterations) const;

    void smooth(int iterations) const;
    [[nodiscard]] int countNeighbours(int x, int y, int target_tile_id) const;


private:
    float m_fill_percent = 0;
    TileMap* m_tilemap = nullptr;
    int m_width = 0, m_height = 0;
    Tile m_tile_1 = {};
    Tile m_tile_2 = {};

};



#endif //PROCEDURALGENERATOR_H
