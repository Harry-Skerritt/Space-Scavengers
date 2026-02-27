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
    Player(SharedContext* context);
    void init() override;
    void update(float dt) override;

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

// Vars
private:
    SharedContext* m_context;

    sf::Sprite m_sprite;
    sf::Texture m_texture;
};



#endif //PLAYER_H
