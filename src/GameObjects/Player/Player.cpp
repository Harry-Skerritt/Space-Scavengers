//
// Created by Harry Skerritt on 17/02/2026.
//

#include "Player.h"

#include "../../Managers/TextureManager/TextureManager.h"

Player::Player(SharedContext *context) : GameObject(context) {

}


void Player::init() {
    m_sprite.setTexture(*m_context->textures->getTexture("player-idle"));

    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

    setGridPos({55, 55});

}

void Player::update(float dt, const TileMap& tile_map) {

}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);

    sf::RectangleShape rect;
    auto size = m_sprite.getLocalBounds().getSize();
    rect.setSize(size);

    sf::Vector2f pos = {
        m_sprite.getPosition().x - size.x/2.0f,
        m_sprite.getPosition().y - size.y/2.0f};

    rect.setPosition(pos);
    rect.setFillColor(sf::Color::Transparent);
    rect.setOutlineColor(sf::Color::Red);
    rect.setOutlineThickness(2.f);
    target.draw(rect, states);
}
