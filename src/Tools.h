//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef TOOLS_H
#define TOOLS_H
#pragma once
#include <iostream>

#include "Managers/CollectableManager/CollectableData.h"
#include "Managers/EnemyManager/EnemyData.h"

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

    inline std::string stringToLower(std::string str) {
        std::transform(str.begin(), str.end(), str.begin(),
            [](unsigned char c){ return std::tolower(c); });
        return str;
    }

    inline std::string stringToUpper(std::string str) {
        std::transform(str.begin(), str.end(), str.begin(),
            [](unsigned char c){ return std::toupper(c); });
        return str;
    }

    inline std::string enemyTypeToString(const EnemyType type) {
        switch (type) {
            case (EnemyType::ALIEN):
                return "Alien";

            case (EnemyType::MARTIAN):
                return "Martian";

            case(EnemyType::UNKNOWN):
                return "Unknown";

            default:
                return "Unknown";
        }
    }

    inline std::string collectableTypeToString(const CollectableTypes type) {
        switch (type) {
            case (CollectableTypes::AMMO):
                return "ammo_pickup";

            case(CollectableTypes::HEALTH):
                return "health_pack";

            case(CollectableTypes::OXYGEN):
                return "oxygen_tank";

            case(CollectableTypes::SHIP_PARTS):
                return "ship_parts";

            default:
                return "Unknown";
        }
    }
}

#endif //TOOLS_H
