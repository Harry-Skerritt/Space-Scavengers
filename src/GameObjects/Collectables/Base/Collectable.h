//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef COLLECTABLE_H
#define COLLECTABLE_H
#pragma once

#include "../../Player/Player.h"


class Collectable : public  GameObject {

// Funcs
public:
    explicit Collectable(SharedContext* context);

    void update(float dt) override;

    virtual std::string getType() = 0;

    virtual void onPickup(Player* player) = 0;

    bool isCollected() const { return m_collected; }
    void collect() { m_collected = true; }


protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
private:
    bool m_collected = false;



};



#endif //COLLECTABLE_H
