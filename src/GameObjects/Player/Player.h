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
#include "../Animator/Animator.h"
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
    // Movement
    std::deque<sf::Vector2i> waypoints;
    std::vector<Tile*> nav_map;

    TileMap* tile_map;
    Pathfinding pathfinding;
    int current_target_index = 0;
    std::vector<Tile*> current_path;
    float move_speed = 500.0f;

    // Anims
    float anim_hold_time = 0.35f;
    sf::Vector2i player_sprite_dims = { 32, 32 };
    Animator animator;

    // Idle
    AnimationData front_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, 0},
        player_sprite_dims
    };

    AnimationData side_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, 32},
        player_sprite_dims
    };

    AnimationData rear_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, 64},
        player_sprite_dims
    };

    // Walk
    AnimationData front_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, 96},
        player_sprite_dims
    };

    AnimationData side_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, 128},
        player_sprite_dims
    };

    AnimationData rear_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, 160},
        player_sprite_dims
    };

};



#endif //PLAYER_H
