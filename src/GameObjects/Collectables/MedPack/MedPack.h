//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef MEDPACK_H
#define MEDPACK_H
#pragma once

#include "../Base/Collectable.h"


class MedPack : public Collectable {
    // Funcs
public:
    MedPack(SharedContext* context);

    void update(float dt) override;

    void onPickup(Player *player) override;

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

    // Vars
private:
    float health_amount = 50.0f;
};



#endif //MEDPACK_H
