//
// Created by Harry Skerritt on 17/02/2026.
//
#ifndef PLAYER_H
#define PLAYER_H
#pragma once

#include <deque>

#include "../Animations/AnimatedObject.h"
#include "../GameObject.h"
#include "../Animations/Animator/Animator.h"
#include "../Pathfinding/Pathfinding.h"
#include "../../Managers/SharedContext.h"
#include "../../Managers/TextureManager/TextureManager.h"

class Player : public AnimatedObject {
// Funcs
public:
    explicit Player(SharedContext* context, TileMap* tile_map);

    void init() override;
    void update(float dt) override;

    void enqueueWaypoint(sf::Vector2i pos);

    void move(float dt);

    float getHealth() const { return m_health; }
    void setHealth(const float health);

    float getOxygen() const { return m_oxygen; }
    void setOxygen(const float oxygen);

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    void handleAnimations();
// Vars
private:

    float player_scale = 1.0f;

    // --- Movement ---
    std::deque<sf::Vector2i> waypoints;
    std::vector<Tile*> nav_map;

    TileMap* tile_map;
    Pathfinding pathfinding;
    int current_target_index = 0;
    std::vector<Tile*> current_path;
    float move_speed = 500.0f;

    // --- Stats ---
    const float MAX_OXYGEN = 255;
    float m_oxygen = MAX_OXYGEN;

    const float MAX_HEALTH = 255;
    float m_health = MAX_HEALTH;


    // --- Animations ---
    float anim_hold_time = 0.12f;
    int sprite_size = 64;
    sf::Vector2i player_sprite_dims = { sprite_size, sprite_size };
    // Idle
    AnimationData front_idle_animation {
        0,
        2,
        anim_hold_time * 2,
        true,
        {0, 0},
        player_sprite_dims
    };

    AnimationData side_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, sprite_size},
        player_sprite_dims
    };

    AnimationData rear_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, (sprite_size * 2)},
        player_sprite_dims
    };

    // Walk
    AnimationData front_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, (sprite_size * 3)},
        player_sprite_dims
    };

    AnimationData side_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, (sprite_size * 4)},
        player_sprite_dims
    };

    AnimationData rear_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, (sprite_size * 5)},
        player_sprite_dims
    };

};



#endif //PLAYER_H
