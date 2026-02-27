//
// Created by Harry Skerritt on 17/02/2026.
//
#ifndef PLAYER_H
#define PLAYER_H
#pragma once

#include "../GameObject.h"
#include "../../Managers/SharedContext.h"

class Player : public GameObject {
// Funcs
public:
    explicit Player(SharedContext* context);

    void init() override;
    void update(float dt, const TileMap& tile_map) override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
private:

};



#endif //PLAYER_H
