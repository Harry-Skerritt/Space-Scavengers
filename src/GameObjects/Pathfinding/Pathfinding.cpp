//
// Created by Harry on 04/03/2026.
//

#include "Pathfinding.h"

#include <queue>
#include <unordered_map>

Pathfinding::Pathfinding(TileMap &tile_map) : tile_map(tile_map) {}

// Heuristic value is generated using the Manhattan Distance
// https://www.datacamp.com/tutorial/manhattan-distance
float Pathfinding::getHeuristic(const GridTileData *start, const GridTileData *goal) {
    return static_cast<float>(std::abs(start->x - goal->x) + std::abs(start->y - goal->y));
}

std::vector<GridTileData *> Pathfinding::findPath(const sf::Vector2i start, const sf::Vector2i goal) {
    GridTileData* start_tile = tile_map.getTile(start.x, start.y);
    GridTileData* goal_tile = tile_map.getTile(goal.x, goal.y);

    if (!start_tile || !goal_tile || goal_tile->is_solid) return {};

    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> to_explore;

    to_explore.push( { start_tile, 0.0f, getHeuristic(start_tile, goal_tile)});




}

