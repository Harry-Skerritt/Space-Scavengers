//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef AMMOPICKUP_H
#define AMMOPICKUP_H
#pragma once

#include "../Base/Collectable.h"


class AmmoPickup : public Collectable {
// Funcs
public:
    AmmoPickup(SharedContext* context);

    void update(float dt) override;

    void onPickup(Player *player) override;

    std::string getType() override { return "ammo_pickup"; }

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

    // Vars
private:
    int ammo_amount = 10;
};



#endif //AMMOPICKUP_H
