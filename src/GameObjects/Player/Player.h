//
// Created by Harry Skerritt on 17/02/2026.
//
#ifndef PLAYER_H
#define PLAYER_H
#pragma once

#include <deque>

#include "../GameObject.h"
#include "../../Managers/SharedContext.h"
#include "../../Managers/TextureManager/TextureManager.h"
#include "../Pathfinding/Pathfinding.h"

class Player : public GameObject {
// Funcs
public:
    explicit Player(SharedContext* context, TileMap* tile_map);

    void init() override;
    void update(float dt) override;

    void enqueueWaypoint(sf::Vector2i pos);

    void move(float dt);

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
private:
    std::deque<sf::Vector2i> waypoints;
    std::vector<GridTileData*> nav_map;

    TileMap* tile_map;
    Pathfinding pathfinding;
    int current_target_index = 0;
    std::vector<GridTileData*> current_path;

    float move_speed = 500.0f;

};



#endif //PLAYER_H
