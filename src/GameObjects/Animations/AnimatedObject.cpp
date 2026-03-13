//
// Created by Harry Skerritt on 13/03/2026.
//

#include "AnimatedObject.h"

AnimatedObject::AnimatedObject(SharedContext *context) : GameObject(context) {}

void AnimatedObject::init() {

}


void AnimatedObject::update(float dt) {
    animator.update(dt);
    const sf::IntRect frame = animator.getUVRect();
    m_sprite.setTextureRect(frame);
    m_sprite.setOrigin(static_cast<float>(frame.width) / 2.0f, static_cast<float>(frame.height));
}

