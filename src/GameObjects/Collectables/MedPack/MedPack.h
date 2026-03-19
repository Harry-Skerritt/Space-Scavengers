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

    std::string getType() override { return "health_pack"; }

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

    // Vars
private:
    float health_amount = 20.0f;
};



#endif //MEDPACK_H
