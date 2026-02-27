//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef PROCEDURALGENERATOR_H
#define PROCEDURALGENERATOR_H
#pragma once
#include "../Tilemap/TileMap.h"


class ProceduralGenerator {

public:
    void setFillPercent(float fill_percent);
    void setTilemap(TileMap* tilemap);
    void setTiles(int tile_1, int tile_2);

    void runGeneration() const;

private:
    float m_fill_percent = 0;
    TileMap* m_tilemap = nullptr;
    int m_tile_1 = 0;
    int m_tile_2 = 0;

};



#endif //PROCEDURALGENERATOR_H
