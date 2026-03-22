//
// Created by Harry Skerritt on 19/03/2026.
//

#include "Collectable.h"

Collectable::Collectable(SharedContext *context)
    : GameObject(context) {}


void Collectable::update(float dt) {
    GameObject::update(dt);
}


void Collectable::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    GameObject::draw(target, states);
}

void Collectable::onPickup(Player *player) {

}


