//
// Created by Harry Skerritt on 21/03/2026.
//

#ifndef ENEMYOBJECT_H
#define ENEMYOBJECT_H
#pragma once

#include "../../Base/Animations/AnimatedObject.h"
#include "../../Pathfinding/Pathfinding.h"

enum class EnemyState {
    IDLE,
    CHASE,
    ATTACK
};

class EnemyObject : public AnimatedObject {
// Funcs
public:
    explicit EnemyObject(SharedContext* context, TileMap* tile_map);
    void setEnemyID(const int id) { enemy_id = id; }

    void update(float dt) override;

    // Movement
    void move(float dt);
    void setMovementTarget(GameObject* target) { movement_target = target; }
    sf::Vector2i getNextGridPos() const { return next_grid_pos; }

    // Stats
    void setHealth(float health);
    float getHealth() const { return health_level; }
    void changeHealth(float amount);
    void enemyHit(float amount);

    bool isAlive() const { return enemy_alive; }
    void setAlive(const bool alive) { enemy_alive = alive; }

    // States
    EnemyState getEnemyState() const { return state; };
    void setAttackRange(const float range) { attack_range = range; }
    void setDetectionRange(const float range) { detection_range = range; }
    float getAttackRange() const { return attack_range; }
    float getDetectionRange() const { return detection_range; }

    void setEnemySpawn(sf::Vector2i pos) { spawn_pos = pos;}

    virtual void attack();

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    void handleAnimations();

// Vars
protected:
    int enemy_id;
    sf::Vector2f player_scale = {1.0f, 1.0f};
    GameObject* movement_target;

private:
    // --- States ---
    EnemyState state;
    sf::Vector2i spawn_pos;
    float detection_range = 20.0f;
    float attack_range = 2.0f;
    float idle_timer = 0.0f;

    // --- Movement ---
    std::vector<Tile*> nav_map;
    TileMap* tile_map;
    sf::Vector2i next_grid_pos;

    Pathfinding pathfinding;
    int current_target_index = 0;
    std::vector<Tile*> current_path;
    float move_speed = 400.0f;

    // --- Stats ---
    const float MAX_HEALTH = 255;
    float health_level = MAX_HEALTH;
    sf::Color hit_colour = sf::Color::Red;
    float hit_timer = 0.0f;

    bool enemy_alive = true;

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



#endif //ENEMYOBJECT_H
