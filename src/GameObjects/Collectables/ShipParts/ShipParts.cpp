//
// Created by Harry Skerritt on 22/03/2026.
//

#include "ShipParts.h"

ShipParts::ShipParts(SharedContext *context)
    : Collectable(context)
{
    setTexture(m_context->textures->getTexture("collectable-ship-parts"));

    const auto sprite_scale_x = TileMap::getTileSize() / sprite_size.x;
    const auto sprite_scale_y = TileMap::getTileSize() / sprite_size.y;
    m_sprite.setScale(sprite_scale_x, sprite_scale_y);
}

void ShipParts::update(float dt) {
    Collectable::update(dt);
}

void ShipParts::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    Collectable::draw(target, states);

    // Debug Bounding Box
    if (m_context->debug_mode) {
        sf::RectangleShape rect;
        auto bounds = m_sprite.getGlobalBounds();
        rect.setSize({bounds.width, bounds.height});
        rect.setPosition({bounds.left, bounds.top});
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(sf::Color::White);
        rect.setOutlineThickness(2.f);
        target.draw(rect, states);
    }
}

void ShipParts::onPickup(Player *player) {
    if (!isCollected()) {
        if (player->canPickupOxygen()) {
            player->changeShipParts(1);
            collect();
        }
    }

}

