//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef ANIMATEDOBJECT_H
#define ANIMATEDOBJECT_H
#pragma once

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
};



#endif //ANIMATEDOBJECT_H
