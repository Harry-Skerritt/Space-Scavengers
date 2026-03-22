//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef BULLET_H
#define BULLET_H
#include "../Base/GameObject.h"


class Bullet : public GameObject {
// Funcs
public:
    Bullet(sf::Vector2f position, sf::Vector2f target, SharedContext* context);

    void update(float dt) override;

    bool isDead() const { return is_dead; }
    void setDead() { is_dead = true; }



protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
private:
    sf::Vector2f m_velocity;
    float m_dist_traveled = 0;
    float m_range = 50000.0f;
    bool is_dead = false;
    float m_speed = 1500.0f;

};



#endif //BULLET_H
