//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef ANIMATEDOBJECT_H
#define ANIMATEDOBJECT_H

#include "../GameObject.h"
#include "Animator/Animator.h"


class AnimatedObject : public GameObject {

// Funcs
public:
    explicit AnimatedObject(SharedContext* context);

    void init() override;
    void update(float dt) override;

protected:
    Animator animator;
    float anim_hold_time = 0.35f;
    int sprite_size = 32;
    sf::Vector2i player_sprite_dims = { sprite_size, sprite_size };
};



#endif //ANIMATEDOBJECT_H
