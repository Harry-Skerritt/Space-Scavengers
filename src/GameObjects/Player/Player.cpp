//
// Created by Harry Skerritt on 17/02/2026.
//

#include "Player.h"

#include <cmath>

Player::Player(SharedContext *context) : GameObject(context) {}


void Player::init() {
    setTexture(m_context->textures->getTexture("player-idle"));
    setGridPos({55, 55});
}

void Player::update(float dt, TileMap& tile_map) {
    move(dt, tile_map);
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

void Player::move(float dt, TileMap& tile_map) {
    if (waypoints.empty()) return;

    if (tile_map.isDirty()) {
        nav_map = tile_map.getNavMap();
        std::cout << "Retrieved NavMap" << std::endl;
    }

    sf::Vector2f target_pos = TileMap::mapGridToWorld(waypoints.front(), m_context->tilemap_size);
    sf::Vector2f player_pos =  m_sprite.getPosition();

    sf::Vector2f direction = target_pos - player_pos;
    float distance = sqrt(pow(direction.x, 2) + pow(direction.y, 2));

    float move_step = move_speed * dt;

    if (distance < move_step) {
        // Already there
        m_sprite.setPosition(target_pos);
        setGridPos(waypoints.front());
        waypoints.pop_front();
        std::cout << "Reached Waypoint" << std::endl;
    } else {
        // Move
        sf::Vector2f velocity = (direction / distance) * move_step;
        m_sprite.move(velocity);
    }
}


void Player::enqueueWaypoint(const sf::Vector2i pos) {
    waypoints.push_back(pos);
}

