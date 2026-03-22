//
// Created by Harry Skerritt on 19/03/2026.
//

#include "Bullet.h"

#include <valarray>

#include "../../Managers/SharedContext.h"
#include "../../Managers/TextureManager/TextureManager.h"

Bullet::Bullet(sf::Vector2f position, sf::Vector2f target, SharedContext *context)
    : GameObject(context)
{
    m_sprite.setTexture(*m_context->textures->getTexture("bullet"));
    setWorldPos(position);

    sf::Vector2f dir = target - position;

    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (len != 0) {
        m_velocity.x = (dir.x / len) * m_speed;
        m_velocity.y = (dir.y / len) * m_speed;
    }
}

void Bullet::update(float dt) {
    m_sprite.move(m_velocity * dt);

    const float speed = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    m_dist_traveled += speed;

    if (m_dist_traveled >= m_range) {
        is_dead = true;
    }
}

void Bullet::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);

    if (m_context->debug_mode) {
        sf::RectangleShape rect;
        rect.setFillColor(sf::Color::Transparent);
        rect.setPosition(getGlobalBounds().getPosition());
        rect.setSize(getGlobalBounds().getSize());
        rect.setOutlineColor(sf::Color::Black);
        rect.setOutlineThickness(2.0f);
        target.draw(rect, states);
    }
}

