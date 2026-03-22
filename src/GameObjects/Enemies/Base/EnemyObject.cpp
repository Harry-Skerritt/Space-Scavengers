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
}

void EnemyObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);

    // Debug Bounding Box
    if (m_context->debug_mode) {
        sf::RectangleShape rect;
        auto bounds = m_sprite.getGlobalBounds();
        rect.setSize({bounds.width, bounds.height});
        rect.setPosition({bounds.left, bounds.top});
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(sf::Color::Red);
        rect.setOutlineThickness(2.f);
        target.draw(rect, states);
    }
}

// --- Movement ---
void EnemyObject::move(float dt) {
    if (movement_target == nullptr) { return; } // Assume non summoned

    auto target_grid_pos = movement_target->getGridPos();

    // As close as possible to target
    float grid_dist = std::abs(m_grid_pos.x - target_grid_pos.x) + std::abs(m_grid_pos.y - target_grid_pos.y);
    if (grid_dist <= 1.0f) {
        current_path.clear();
        m_direction = Direction::NEUTRAL;
        return;
    }

    // Check if loc is unreachable
    if (current_path.empty()) {
        current_path = pathfinding.findPath(m_grid_pos, target_grid_pos);
        current_target_index = 0;
        if (current_path.empty()) return;
    }

    // Check if arrived
    if (current_target_index >= current_path.size()) {
        // Finished moving
        current_path.clear();
        m_direction = Direction::NEUTRAL;
        return;
    }

    // Occupancy Check
    const auto current_node = current_path.at(current_target_index);
    sf::Vector2i next_tile(current_node->x, current_node->y);

    if (next_tile != m_grid_pos && m_context->tilemap->isTileOccupied(next_tile) != OccupancyType::UNOCCUPIED) {
        m_direction = Direction::NEUTRAL;
        current_path.clear();
        return;
    }

    const sf::Vector2f target_pos = TileMap::mapGridToWorld(
        {current_node->x, current_node->y}, m_context->tilemap_size);



    const sf::Vector2 dir = target_pos - m_sprite.getPosition();
    const auto distance = static_cast<float>(sqrt(dir.x * dir.x + dir.y * dir.y));

    if (distance > 0.1f) {
        if (std::abs(dir.x) > std::abs(dir.y)) {
            // Horizontal
            m_direction = (dir.x > 0) ? Direction::RIGHT : Direction::LEFT;
        } else {
            m_direction = (dir.y > 0) ? Direction::DOWN : Direction::UP;
        }
    }

    if (const float move_step = move_speed * dt; distance <= move_step) {
        m_sprite.setPosition(target_pos);
        current_target_index++;
        m_grid_pos = {current_node->x, current_node->y};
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



