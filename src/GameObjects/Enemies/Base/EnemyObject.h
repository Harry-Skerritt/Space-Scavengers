//
// Created by Harry Skerritt on 21/03/2026.
//

#ifndef ENEMYOBJECT_H
#define ENEMYOBJECT_H
#pragma once

#include "../../Base/Animations/AnimatedObject.h"
#include "../../Pathfinding/Pathfinding.h"


class EnemyObject : public AnimatedObject {
// Funcs
public:
    explicit EnemyObject(SharedContext* context, TileMap* tile_map);
    void setEnemyID(const int id) { enemy_id = id; }

    void update(float dt) override;

    // Movement
    void move(float dt);
    void setMovementTarget(GameObject* target) { movement_target = target; }
    void setAttackRange(const float range) { m_attack_range = range; }
    sf::Vector2i getNextGridPos() const { return m_next_grid_pos; }

    // Stats
    float getHealth() const { return health_level; }
    void changeHealth(float amount);

    bool isAlive() const { return enemy_alive; }
    void setAlive(const bool alive) { enemy_alive = alive; }


    virtual void attack();

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    void handleAnimations();

// Vars
protected:
    sf::Vector2f player_scale = {1.0f, 1.0f};

private:

    int enemy_id = -1;

    // --- Movement ---
    std::vector<Tile*> nav_map;
    TileMap* tile_map;
    GameObject* movement_target;

    sf::Vector2i m_next_grid_pos;

    Pathfinding pathfinding;
    int current_target_index = 0;
    std::vector<Tile*> current_path;
    float move_speed = 400.0f;

    // --- Stats ---
    const float MAX_HEALTH = 255;
    float health_level = MAX_HEALTH;

    bool enemy_alive = true;

    float m_attack_range = 2.0f;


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
