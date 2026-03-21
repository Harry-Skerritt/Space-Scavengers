//
// Created by Harry Skerritt on 21/03/2026.
//

#ifndef ALIENENEMY_H
#define ALIENENEMY_H
#pragma once

#include "Base/EnemyObject.h"


class AlienEnemy : public EnemyObject {
// Funcs
public:
    explicit AlienEnemy(SharedContext* context, TileMap* tile_map);

    void update(float dt) override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};



#endif //ALIENENEMY_H
