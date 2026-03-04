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

class Player : public GameObject {
// Funcs
public:
    explicit Player(SharedContext* context);

    void init() override;
    void update(float dt, TileMap& tile_map) override;

    void enqueueWaypoint(sf::Vector2i pos);

    void move(float dt, TileMap& tile_map);

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
private:
    std::deque<sf::Vector2i> waypoints;
    std::vector<GridTileData*> nav_map;

    float move_speed = 500.0f;

};



#endif //PLAYER_H
