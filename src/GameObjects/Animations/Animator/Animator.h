//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef ANIMATION_H
#define ANIMATION_H
#pragma once

#include <string>
#include <map>

#include <SFML/Graphics.hpp>

struct AnimationData {
    int start_frame;
    int frame_count;
    float hold_time;
    bool is_looping;

    sf::Vector2i start_frame_pos;
    sf::Vector2i frame_dimensions;
};


class Animator {
// Funcs
public:
    void addAnimation(const std::string &name, AnimationData data);
    void play(const std::string &name);
    void playOnce(const std::string &name);
    void update(float dt);

    [[nodiscard]] sf::IntRect getUVRect() const;

// Vars
private:
    std::map<std::string, AnimationData> m_animations;
    AnimationData* m_current_animation = nullptr;
    std::string m_current_animation_name;
    float m_timer = 0.0f;
    int m_current_frame = 0;

};



#endif //ANIMATION_H
