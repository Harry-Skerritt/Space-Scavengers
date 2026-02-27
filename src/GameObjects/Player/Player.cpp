//
// Created by Harry Skerritt on 17/02/2026.
//

#include "Player.h"

#include "../../Managers/TextureManager/TextureManager.h"

Player::Player(SharedContext *context) : m_context(context) {

}


void Player::init() {
    m_texture = *m_context->textures->getTexture("player-idle");
    m_sprite.setTexture(m_texture);

}

void Player::update(float dt) {

}

void Player::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(m_sprite, states);
}
