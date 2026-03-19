//
// Created by Harry Skerritt on 27/02/2026.
//

#include "Animator.h"

#include <iostream>

void Animator::addAnimation(const std::string &name, const AnimationData data) {
    m_animations[name] = data;
}

void Animator::play(const std::string &name) {
    if (m_current_animation_name == name) return;

    try {
        m_current_animation = &m_animations.at(name);
        m_current_animation_name = name;

        m_current_frame = 0;
        m_timer = 0.0f;
    } catch (std::out_of_range &e) {
        std::cout << "[Animator] Cannot find animation \" "<< name << "\". E: " << e.what() << std::endl;
        m_current_animation = nullptr;
        m_current_animation_name = "";
    }
}

void Animator::playOnce(const std::string &name) {
    try {
        m_current_animation = &m_animations.at(name);
        m_current_animation->is_looping = false; // Only play once
        m_current_animation_name = name;

        m_current_frame = 0;
        m_timer = 0.0f;
    } catch (std::out_of_range &e) {
        std::cout << "[Animator] Cannot find animation \" "<< name << "\". E: " << e.what() << std::endl;
        m_current_animation = nullptr;
        m_current_animation_name = "";
    }
}


void Animator::update(float dt) {
    if (m_current_animation == nullptr) return;

    m_timer += dt;

    while (m_timer >= m_current_animation->hold_time) {
        m_timer -= m_current_animation->hold_time;

        // Advance Frame
        if (++m_current_frame >= m_current_animation->frame_count) {
            if (m_current_animation->is_looping) {
                m_current_frame = 0;
            } else {
                m_current_animation = nullptr;
                break;
            }

        }
    }
}

sf::IntRect Animator::getUVRect() const {
    if (m_current_animation == nullptr)
        return {0, 0, 32, 32}; // Todo: Decide if to keep default?

    int left = m_current_animation->start_frame_pos.x + (m_current_frame * m_current_animation->frame_dimensions.x);
    int top = m_current_animation->start_frame_pos.y;
    int width = m_current_animation->frame_dimensions.x;
    int height = m_current_animation->frame_dimensions.y;

    return {left, top, width, height};
}



