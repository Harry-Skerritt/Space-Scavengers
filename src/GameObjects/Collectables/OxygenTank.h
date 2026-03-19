//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef OXYGENTANK_H
#define OXYGENTANK_H
#include "Base/Collectable.h"


class OxygenTank : public Collectable {
// Funcs
public:
    OxygenTank(SharedContext* context);

    void update(float dt) override;

    void onPickup(GameObject *object) override;

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

// Vars
private:
    float sprite_size = 64.0f;


};



#endif //OXYGENTANK_H
