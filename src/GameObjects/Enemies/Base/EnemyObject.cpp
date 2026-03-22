//
// Created by Harry Skerritt on 21/03/2026.
//

#include <iostream>
#include <cmath>
#include "EnemyObject.h"

#include "../../../Managers/SharedContext.h"

EnemyObject::EnemyObject(SharedContext *context, TileMap *tile_map)
    : AnimatedObject(context), tile_map(tile_map), pathfinding(tile_map)
{
    animator.addAnimation("idle-front", front_idle_animation);
    animator.addAnimation("idle-side", side_idle_animation);
    animator.addAnimation("idle-rear", rear_idle_animation);

    animator.addAnimation("walk-front", front_walk_animation);
    animator.addAnimation("walk-side", side_walk_animation);
    animator.addAnimation("walk-rear", rear_walk_animation);
}

void EnemyObject::update(float dt) {
    AnimatedObject::update(dt);
    handleAnimations();
    move(dt);

    if (hit_timer > 0.0f) {
        hit_timer -= dt;

        if (hit_timer <= 0.0f) {
            m_sprite.setColor(sf::Color::White);
            hit_timer = 0.0f;
        }
    }
}

void EnemyObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);
}

// --- Movement ---
void EnemyObject::move(float dt) {
    if (movement_target == nullptr) { return; } // Assume non summoned

    auto target_grid_pos = movement_target->getGridPos();
    float dist_to_target = std::abs(m_grid_pos.x - target_grid_pos.x) + std::abs(m_grid_pos.y - target_grid_pos.y);

    // State Changes
    if (dist_to_target <= attack_range) {
        if (state != EnemyState::ATTACK) {
            state = EnemyState::ATTACK;
            current_path.clear();
        }
    }
    else if (dist_to_target <= detection_range) {
        if (state != EnemyState::CHASE) {
            state = EnemyState::CHASE;
            current_path.clear();
        }
    }
    else {
        if (state != EnemyState::IDLE) {
            state = EnemyState::IDLE;
            setEnemySpawn(m_grid_pos);
            current_path.clear();
        }
    }

    // State Logic
    switch (state) {
        case EnemyState::ATTACK:
            m_direction = Direction::NEUTRAL;
            attack();
            return;

        case EnemyState::CHASE:
            if (current_path.empty()) {
                current_path = pathfinding.findPath(m_grid_pos, target_grid_pos);
                current_target_index = 0;
            }
            break;

        case EnemyState::IDLE:
            idle_timer -= dt;
            if (current_path.empty() && idle_timer <= 0) {
                const sf::Vector2i idle_target = spawn_pos + sf::Vector2i((rand() % 5) - 2, (rand() % 5) - 2);
                current_path = pathfinding.findPath(m_grid_pos, idle_target);
                current_target_index = 0;
                idle_timer = 1.5;
            }
            break;
    }


    // No path
    if (current_path.empty()) {
        m_direction = Direction::NEUTRAL;
        return;
    }

    // Occupancy Check
    if (current_target_index >= current_path.size()) {
        current_path.clear();
        current_target_index = 0;
        m_direction = Direction::NEUTRAL;
        return;
    }

    const auto current_node = current_path.at(current_target_index);
    sf::Vector2i next_tile(current_node->x, current_node->y);

    if (next_tile != m_grid_pos && next_tile != next_grid_pos) {
        if (m_context->tilemap->isTileOccupied(next_tile) != OccupancyType::UNOCCUPIED) {
            m_direction = Direction::NEUTRAL;
            current_path.clear();
            return;
        }
    }

    next_grid_pos = next_tile;

    // Movement
    const sf::Vector2f target_pos = TileMap::mapGridToWorld(next_tile, m_context->tilemap_size);
    const sf::Vector2 dir = target_pos - m_sprite.getPosition();
    const auto distance = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (distance > 0.1f) {
        if (std::abs(dir.x) > std::abs(dir.y)) {
            // Horizontal
            m_direction = (dir.x > 0) ? Direction::RIGHT : Direction::LEFT;
        } else {
            m_direction = (dir.y > 0) ? Direction::DOWN : Direction::UP;
        }
    }

    const float move_step = move_speed * dt;
    if (distance <= move_step) {
        // Arrived
        m_sprite.setPosition(target_pos);
        m_grid_pos = next_tile;
        next_grid_pos = next_tile;
        current_target_index++;
    } else {
        const sf::Vector2f velocity = (dir / distance) * move_step;
        m_sprite.move(velocity);
    }
}

// --- Stats ---
void EnemyObject::changeHealth(const float amount) {
    health_level += amount;

    if (health_level <= 0.0f) {
        health_level = 0.0f;
        enemy_alive = false;
        std::cout << "[EnemyManager] Enemy #" << enemy_id << " dead" << std::endl;
    }

    if (health_level > MAX_HEALTH) {
        health_level = MAX_HEALTH;
    }
}

void EnemyObject::setHealth(const float health) {
    health_level = health;

    if (health_level <= 0.0f) {
        health_level = 0.0f;
        enemy_alive = false;
    }

    if (health_level > MAX_HEALTH) {
        health_level = MAX_HEALTH;
    }
}

void EnemyObject::enemyHit(float amount) {
    changeHealth(amount);
    m_sprite.setColor(hit_colour);
    hit_timer = 0.2f;
}


void EnemyObject::attack() {
    std::cout << "EnemyObject::attack" << std::endl;
}


// --- PRIVATE ---
void EnemyObject::handleAnimations() {
    if (m_direction == Direction::NEUTRAL) {
        // Not Moving
        animator.play("idle-front");
        m_sprite.setScale(player_scale.x, player_scale.y);
    } else if (m_direction == Direction::RIGHT) {
        animator.play("walk-side");
        m_sprite.setScale(player_scale.x, player_scale.y);
    } else if (m_direction == Direction::LEFT) {
        animator.play("walk-side");
        m_sprite.setScale(-player_scale.x, player_scale.y);
    } else if (m_direction == Direction::UP) {
        animator.play("walk-rear");
        m_sprite.setScale(player_scale.x, player_scale.y);
    } else if (m_direction == Direction::DOWN) {
        animator.play("walk-front");
        m_sprite.setScale(player_scale.x, player_scale.y);
    }
}



