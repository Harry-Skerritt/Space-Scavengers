//
// Created by Harry Skerritt on 17/02/2026.
//

#include "GameObject.h"

#include "../../Game.h"
#include "../../Managers/SharedContext.h"

GameObject::GameObject(SharedContext* context)
    : m_context(context), m_grid_pos(0, 0), m_world_pos(0.f, 0.f) {}

// Virtual
void GameObject::init() {}

void GameObject::update(float dt) {
    m_sprite.setPosition(m_world_pos);
}

void GameObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    if (is_visible) {
        states.transform *= getTransform();
        target.draw(m_sprite, states);
    }
}

void GameObject::setTexture(sf::Texture *texture) {
    m_texture = texture;
    m_sprite.setTexture(*m_texture);

    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
}


void GameObject::setGridPos(const sf::Vector2i &pos) {
    m_grid_pos = pos;
    m_world_pos = TileMap::mapGridToWorld(pos, m_context->tilemap_size);
    m_sprite.setPosition(m_world_pos);
}

void GameObject::setWorldPos(const sf::Vector2f &pos) {
    m_world_pos = pos;
    m_grid_pos = TileMap::mapWorldToGrid(pos, m_context->tilemap_size);
    m_sprite.setPosition(m_world_pos);
}


