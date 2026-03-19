//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef OXYGENTANK_H
#define OXYGENTANK_H
#pragma once

#include "../Base/Collectable.h"

class OxygenTank : public Collectable {
// Funcs
public:
    OxygenTank(SharedContext* context);

    void update(float dt) override;

    void onPickup(Player *player) override;

    std::string getType() override { return "oxygen_tank"; }

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

// Vars
private:
    float oxygen_amount = 20.0f;



};



#endif //OXYGENTANK_H
