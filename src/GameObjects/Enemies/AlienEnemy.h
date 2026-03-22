//
// Created by Harry Skerritt on 21/03/2026.
//

#ifndef ALIENENEMY_H
#define ALIENENEMY_H
#pragma once

#include "Base/EnemyObject.h"
#include "../../GameObjects/Bullet/Bullet.h"

class AlienEnemy : public EnemyObject {
// Funcs
public:
    explicit AlienEnemy(SharedContext* context, TileMap* tile_map);

    void update(float dt) override;

    void attack() override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;


// Vars
private:
    float m_attack_cooldown = 2.0f;
    float m_attack_timer = 0.0f;

    std::vector<Bullet> bullets;


};



#endif //ALIENENEMY_H
