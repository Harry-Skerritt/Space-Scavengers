//
// Created by Harry Skerritt on 27/02/2026.
//

#include "Animator.h"

#include <iostream>

void Animator::addAnimation(const std::string &name, const AnimationData data) {
    m_animations[name] = data;
}

void Animator::play(const std::string &name) {
    try {
        m_current_animation = &m_animations.at(name);
    } catch (std::out_of_range &e) {
        std::cout << "[Animator] Cannot find animation \" "<< name << "\". E: " << e.what() << std::endl;
        m_current_animation = nullptr;
    }
}

void Animator::update(float dt) {

}

sf::IntRect Animator::getUVRect() const {

}



