//
// Created by Harry Skerritt on 22/03/2026.
//

#ifndef MARTIANENEMY_H
#define MARTIANENEMY_H
#include "../Base/EnemyObject.h"


class MartianEnemy : public EnemyObject {
// Funcs
public:
    explicit MartianEnemy(SharedContext* context, TileMap* tile_map);

    void update(float dt) override;

    void attack() override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;


    // Vars
private:
    float m_attack_cooldown = 2.0f;
    float m_attack_timer = 0.0f;
    int chance_of_hit = 60; // 60%


};



#endif //MARTIANENEMY_H
