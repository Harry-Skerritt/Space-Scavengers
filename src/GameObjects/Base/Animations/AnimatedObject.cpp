//
// Created by Harry Skerritt on 13/03/2026.
//

#include "AnimatedObject.h"

AnimatedObject::AnimatedObject(SharedContext* context) : GameObject(context) {}

void AnimatedObject::update(float dt) {
    animator.update(dt);
    const sf::IntRect frame = animator.getUVRect();
    m_sprite.setTextureRect(frame);
}

