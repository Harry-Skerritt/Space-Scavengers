//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef TOOLS_H
#define TOOLS_H

namespace Tools {
    inline sf::Vector2f getPositionScaling(const sf::RenderWindow& window, const sf::Vector2f base_pos) {
        constexpr float base_width = 1280.0f;
        constexpr float base_height = 720.0f;

        const sf::Vector2u window_size = window.getSize();

        const float scale_X = static_cast<float>(window_size.x) / base_width;
        const float scale_Y = static_cast<float>(window_size.y) / base_height;

        const sf::Vector2f scaled_pos = {base_pos.x * scale_X, base_pos.y * scale_Y};
        return scaled_pos;
    }

}

#endif //TOOLS_H
