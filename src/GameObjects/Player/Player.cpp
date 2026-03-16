//
// Created by Harry Skerritt on 17/02/2026.
//

#include "Player.h"

#include <cmath>

Player::Player(SharedContext* context, TileMap* tile_map)
    : AnimatedObject(context), tile_map(tile_map), pathfinding(tile_map)
{
    animator.addAnimation("idle-front", front_idle_animation);
    animator.addAnimation("idle-side", side_idle_animation);
    animator.addAnimation("idle-rear", rear_idle_animation);

    animator.addAnimation("walk-front", front_walk_animation);
    animator.addAnimation("walk-side", side_walk_animation);
    animator.addAnimation("walk-rear", rear_walk_animation);

}


void Player::init() {
    player_scale = TileMap::getTileSize() / static_cast<float>(sprite_size);

    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("player-main"));
    m_sprite.setScale(player_scale, player_scale);


    setGridPos({55, 55});

    animator.play("idle-front");
}

void Player::update(float dt) {
    AnimatedObject::update(dt);
    handleAnimations();

    updateOxygen(dt);


    move(dt);
}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);


    // Debug Bounding Box
    sf::RectangleShape rect;
    auto bounds = m_sprite.getGlobalBounds();
    rect.setSize({bounds.width, bounds.height});
    rect.setPosition({bounds.left, bounds.top});
    rect.setFillColor(sf::Color::Transparent);
    rect.setOutlineColor(sf::Color::Red);
    rect.setOutlineThickness(2.f);
    target.draw(rect, states);
}

void Player::move(float dt) {
    if (current_path.empty() && !waypoints.empty()) {
        current_path = pathfinding.findPath(m_grid_pos, waypoints.front());
        current_target_index = 0;

        if (current_path.empty()) {
            // Unreachable
            waypoints.pop_front();
            return;
        }
    }

    if (current_target_index >= current_path.size()) {
        current_path.clear();
        if (!waypoints.empty()) waypoints.pop_front();

        m_direction = Direction::NEUTRAL;
        return;
    }

    const auto current_node = current_path.at(current_target_index);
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


void Player::enqueueWaypoint(const sf::Vector2i pos) {
    waypoints.push_back(pos);
}

// --- Oxygen and Health ---
float Player::getOxygenPercentage() const {
    if (MAX_OXYGEN <= 0.0f ) return 0.0f;

    float oxygen = std::max(0.0f, oxygen_level);
    return (oxygen / MAX_OXYGEN);
}

void Player::setOxygen(const float oxygen) {
    oxygen_level = oxygen;

    if (oxygen_level <= 0.0f) {
        oxygen_level = 0.0f;
    }

    if (oxygen_level > MAX_OXYGEN) {
        oxygen_level = MAX_OXYGEN;
    }
}

float Player::getHealthPercentage() const {
    if (MAX_HEALTH <= 0.0f) return 0.0f;

    float health = std::max(0.0f, health_level);
    return (health / MAX_HEALTH);
}

void Player::setHealth(const float health) {
    health_level = health;

    if (health_level <= 0.0f) {
        health_level = 0.0f;
        player_alive = false;
    }

    if (health_level > MAX_HEALTH) {
        health_level = MAX_HEALTH;
    }
}

void Player::changeOxygen(const float amount) {
    oxygen_level += amount;

    if (oxygen_level < 0.0f) {
        oxygen_level = 0.0f;
    } else if (oxygen_level > MAX_OXYGEN) {
        oxygen_level = MAX_OXYGEN;
    }
}

void Player::changeHealth(const float amount) {
    health_level += amount;

    if (health_level <= 0.0f) {
        health_level = 0.0f;
        player_alive = false;
        std::cout << "Player dead" << std::endl;
    }

    if (health_level > MAX_HEALTH) {
        health_level = MAX_HEALTH;
    }
}

void Player::hurtPlayer(float amount) {
    changeHealth(amount);
    std::cout << "Player hurt" << std::endl;
    // Todo: Show hurt graphic;
}


void Player::updateOxygen(float dt) {
    oxygen_timer += dt;

    // Once a second
    while (oxygen_timer >= 1.0f) {
        oxygen_timer -= 1.0f;

        if (oxygen_level > 0.0f) {
             changeOxygen(-oxygen_depreciation_rate);
        } else if (player_alive) {
            // Player out of oxygen;
            hurtPlayer(-no_oxygen_harm_amount);
        }
    }
}


// --- PRIVATE ---
void Player::handleAnimations() {
    if (m_direction == Direction::NEUTRAL) {
        // Not Moving
        animator.play("idle-front");
        m_sprite.setScale(player_scale, player_scale);
    } else if (m_direction == Direction::RIGHT) {
        animator.play("walk-side");
        m_sprite.setScale(player_scale, player_scale);
    } else if (m_direction == Direction::LEFT) {
        animator.play("walk-side");
        m_sprite.setScale(-player_scale, player_scale);
    } else if (m_direction == Direction::UP) {
        animator.play("walk-rear");
        m_sprite.setScale(player_scale, player_scale);
    } else if (m_direction == Direction::DOWN) {
        animator.play("walk-front");
        m_sprite.setScale(player_scale, player_scale);
    }
}


