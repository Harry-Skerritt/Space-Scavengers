//
// Created by Harry Skerritt on 17/02/2026.
//
#ifndef PLAYER_H
#define PLAYER_H
#pragma once

#include <deque>

#include "../Base/Animations/AnimatedObject.h"
#include "../Base/GameObject.h"
#include "../Base/Animations/Animator/Animator.h"
#include "../Pathfinding/Pathfinding.h"
#include "../../Managers/SharedContext.h"
#include "../../Managers/TextureManager/TextureManager.h"
#include "../../UI/Base/UIElement.h"

class Player : public AnimatedObject {
// Funcs
public:
    explicit Player(SharedContext* context, TileMap* tile_map);

    void init() override;
    void update(float dt) override;

    // Movement
    void move(float dt);
    void enqueueWaypoint(sf::Vector2i pos);

    // Spawn
    void setPlayerSpawn(sf::Vector2i pos) { spawn_loc = pos; }
    sf::Vector2i getPlayerSpawn() const { return spawn_loc; }

    void respawnPlayer();

    // Stats
    float getHealth() const { return health_level; }
    float getHealthPercentage() const;
    void setHealth(float health);
    void changeHealth(float amount);

    bool isPlayerAlive() const { return player_alive; }
    void setPlayerAlive(const bool alive) { player_alive = alive; }

    float getOxygen() const { return oxygen_level; }
    float getOxygenPercentage() const;
    void setOxygen(float oxygen);
    void changeOxygen(float amount);

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    void handleAnimations();
// Vars
private:
    float player_scale = 1.0f;

    sf::Vector2i spawn_loc; // In grid pos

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
    float oxygen_level = MAX_OXYGEN;

    const float MAX_HEALTH = 255;
    float health_level = MAX_HEALTH;

    bool player_alive = true;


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
