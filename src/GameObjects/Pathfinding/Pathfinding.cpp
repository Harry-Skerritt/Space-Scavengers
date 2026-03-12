//
// Created by Harry on 04/03/2026.
//

#include "Pathfinding.h"

#include <iostream>
#include <queue>
#include <unordered_map>

Pathfinding::Pathfinding(TileMap *tile_map) : tile_map(tile_map) {}

// Heuristic value is generated using the Manhattan Distance
// https://www.datacamp.com/tutorial/manhattan-distance
float Pathfinding::getHeuristic(const GridTileData *start, const GridTileData *goal) {
    return static_cast<float>(std::abs(start->x - goal->x) + std::abs(start->y - goal->y));
}

std::vector<GridTileData*> Pathfinding::findPath(const sf::Vector2i start, const sf::Vector2i goal) {
    GridTileData* start_tile = tile_map->getTile(start.x, start.y);
    const GridTileData* goal_tile = tile_map->getTile(goal.x, goal.y);

    if (!start_tile || !goal_tile || goal_tile->is_solid) return {};

    std::priority_queue<Node, std::vector<Node>, std::greater<>> to_explore;
    std::unordered_map<GridTileData*, GridTileData*> explored;
    std::unordered_map<GridTileData*, float> g_score;

    g_score[start_tile] = 0.0f;
    to_explore.push( { start_tile, 0.0f, getHeuristic(start_tile, goal_tile)});

    while (!to_explore.empty()) {
        GridTileData* current_tile = to_explore.top().tile;
        to_explore.pop();

        if (current_tile == goal_tile) {
            std::vector<GridTileData*> path;
            while (current_tile != nullptr) {
                path.push_back(current_tile);
                current_tile = (explored.count(current_tile)) ? explored[current_tile] : nullptr;
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (GridTileData* neighbour : tile_map->getNeighbours(current_tile->x, current_tile->y)) {
            float tentative_score = g_score[current_tile] + 1.0f;

            if (!g_score.count(neighbour) || tentative_score < g_score[neighbour]) {
                explored[neighbour] = current_tile;
                g_score[neighbour] = tentative_score;
                const float f_score = tentative_score + getHeuristic(neighbour, goal_tile);
                to_explore.push({ neighbour, tentative_score, f_score });
            }
        }
    }

    return {};

}



