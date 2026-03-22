//
// Created by Harry Skerritt on 22/03/2026.
//

#ifndef COLLECTABLEDATA_H
#define COLLECTABLEDATA_H
#pragma once

#include <memory>
#include <SFML/Graphics.hpp>
#include "../../GameObjects/Collectables/Base/Collectable.h"


enum class CollectableTypes {
    UNKNOWN = 0,
    OXYGEN,
    HEALTH,
    SHIP_PARTS,
    AMMO,
};

struct CollectableData {
    int collectable_id;
    CollectableTypes type = CollectableTypes::UNKNOWN;
    std::unique_ptr<Collectable> object = nullptr;
    sf::Vector2i pos = sf::Vector2i(0, 0);
};

#endif //COLLECTABLEDATA_H
