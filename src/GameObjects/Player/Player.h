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

    void update(float dt) override;

    // Movement
    void move(float dt);
    void enqueueWaypoint(sf::Vector2i pos);
    void clearWaypoints();

    // Spawn
    void setPlayerSpawn(sf::Vector2i pos) { spawn_loc = pos; }
    sf::Vector2i getPlayerSpawn() const { return spawn_loc; }

    void respawnPlayer();

    // Stats
    float getHealth() const { return health_level; }
    float getHealthPercentage() const;
    void setHealth(float health);
    void changeHealth(float amount);
    bool canPickupHealth() const { return can_pickup_health; }


    bool isPlayerAlive() const { return player_alive; }
    void setPlayerAlive(const bool alive) { player_alive = alive; }

    float getOxygen() const { return oxygen_level; }
    float getOxygenPercentage() const;
    void setOxygen(float oxygen);
    void changeOxygen(float amount);
    bool canPickupOxygen() const { return can_pickup_oxygen; }

    // Ammo
    int getAmmo() const { return ammo_level; }
    void setAmmo(const int ammo) { ammo_level = ammo; }
    void changeAmmo(int amount);
    bool canPickupAmmo() const { return can_pickup_ammo; }

    // Ship Parts
    int getShipParts() const { return collected_ship_parts; }
    void setShipParts(const int amount) { collected_ship_parts = amount; }
    void changeShipParts(const int amount);

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    void handleAnimations();
    void checkAllowedPickups();
// Vars
private:
    sf::Vector2f player_scale = {1.0f, 1.0f};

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
    bool can_pickup_oxygen = true;

    const float MAX_HEALTH = 255;
    float health_level = MAX_HEALTH;
    bool can_pickup_health = true;

    bool player_alive = true;

    // --- Ammo ---
    const int STARTING_AMMO = 100;
    const int MAX_AMMO = 999;
    int ammo_level = STARTING_AMMO;
    bool can_pickup_ammo = true;

    // --- Ship Parts ---
    int collected_ship_parts = 0;


    // --- Animations ---
    float anim_hold_time = 0.12f;
    sf::Vector2i sprite_size_i = static_cast<sf::Vector2i>(sprite_size);

    // Idle
    AnimationData front_idle_animation {
        0,
        2,
        anim_hold_time * 2,
        true,
        {0, 0},
        sprite_size_i
    };

    AnimationData side_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, sprite_size_i.x},
        sprite_size_i
    };

    AnimationData rear_idle_animation {
        0,
        2,
        anim_hold_time,
        true,
        {0, (sprite_size_i.x * 2)},
        sprite_size_i
    };

    // Walk
    AnimationData front_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, (sprite_size_i.x * 3)},
        sprite_size_i
    };

    AnimationData side_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, (sprite_size_i.x * 4)},
        sprite_size_i
    };

    AnimationData rear_walk_animation {
        0,
        4,
        anim_hold_time,
        true,
        {0, (sprite_size_i.x * 5)},
        sprite_size_i
    };

};



#endif //PLAYER_H
