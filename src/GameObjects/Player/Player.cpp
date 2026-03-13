//
// Created by Harry Skerritt on 17/02/2026.
//

#include "Player.h"

#include <cmath>

Player::Player(SharedContext *context, TileMap* tile_map)
    : GameObject(context), tile_map(tile_map), pathfinding(tile_map)
{
    animator.addAnimation("idle-front", front_idle_animation);
    animator.addAnimation("idle-side", side_idle_animation);
    animator.addAnimation("idle-rear", rear_idle_animation);

    animator.addAnimation("walk-front", front_walk_animation);
    animator.addAnimation("walk-side", side_walk_animation);
    animator.addAnimation("walk-rear", rear_walk_animation);
}


void Player::init() {
    setTexture(m_context->textures->getTexture("player-main"));
    setGridPos({55, 55});

    m_sprite.setScale(2.0f, 2.0f);
    animator.play("idle-front");
}

void Player::update(float dt) {
    move(dt);

    animator.update(dt);

    const sf::IntRect frame = animator.getUVRect();
    m_sprite.setTextureRect(frame);
    m_sprite.setOrigin(static_cast<float>(frame.width) / 2.0f, static_cast<float>(frame.height) / 2.0f);
}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);

    sf::RectangleShape rect;
    auto size = m_sprite.getLocalBounds().getSize();
    rect.setSize(size);

    sf::Vector2f pos = {
        m_sprite.getPosition().x - size.x/2.0f,
        m_sprite.getPosition().y - size.y/2.0f};

    // Debug Bounding Box
    rect.setPosition(pos);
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
        return;
    }

    const auto current_node = current_path.at(current_target_index);
    const sf::Vector2f target_pos = TileMap::mapGridToWorld(
        {current_node->x, current_node->y}, m_context->tilemap_size);

    const sf::Vector2 dir = target_pos - m_sprite.getPosition();
    const auto distance = static_cast<float>(sqrt(dir.x * dir.x + dir.y * dir.y));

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

