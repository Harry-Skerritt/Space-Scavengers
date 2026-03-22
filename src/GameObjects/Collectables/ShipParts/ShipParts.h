//
// Created by Harry Skerritt on 22/03/2026.
//

#ifndef SHIPPARTS_H
#define SHIPPARTS_H
#include "../Base/Collectable.h"


class ShipParts : public Collectable {
// Funcs
public:
    ShipParts(SharedContext* context);

    void update(float dt) override;
    void onPickup(Player *player) override;

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

};



#endif //SHIPPARTS_H
