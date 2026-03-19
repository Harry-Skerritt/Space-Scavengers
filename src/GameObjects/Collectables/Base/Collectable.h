//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef COLLECTABLE_H
#define COLLECTABLE_H
#include "../../Base/GameObject.h"


class Collectable : public  GameObject {

// Funcs
public:
    explicit Collectable(SharedContext* context);

    void update(float dt) override;

    virtual void onPickup(GameObject* object) = 0;


protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};



#endif //COLLECTABLE_H
