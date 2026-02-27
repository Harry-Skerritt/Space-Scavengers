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

    setGridPos({10, 10});

}

void Player::update(float dt, const TileMap& tile_map) {

}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);

    sf::RectangleShape rect;
    rect.setSize(m_sprite.getLocalBounds().getSize());
    rect.setPosition(m_sprite.getPosition());
    rect.setFillColor(sf::Color::Transparent);
    rect.setOutlineColor(sf::Color::Red);
    rect.setOutlineThickness(2.f);
    //target.draw(rect, states);
}
