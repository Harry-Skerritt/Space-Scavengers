//
// Created by Harry on 04/03/2026.
//

#ifndef TOPDOWNSFML_PATHFINDING_H
#define TOPDOWNSFML_PATHFINDING_H
#pragma once

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../World/Tilemap/TileMap.h"

struct Node {
    GridTileData* tile;
    float g_score;
    float f_score;

    bool operator>(const Node& node) const { return f_score > node.f_score;}
};

class Pathfinding {
// Funcs
public:
    explicit Pathfinding(TileMap& tile_map);
    std::vector<GridTileData*> findPath(sf::Vector2i start, sf::Vector2i goal);

private:
    float getHeuristic(const GridTileData* start, const GridTileData* goal);


// Vars
private:
    TileMap& tile_map;

};


#endif //TOPDOWNSFML_PATHFINDING_H