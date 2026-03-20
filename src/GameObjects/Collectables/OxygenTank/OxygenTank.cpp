//
// Created by Harry Skerritt on 19/03/2026.
//

#include "OxygenTank.h"

#include "../../../Managers/SharedContext.h"
#include "../../../Managers/TextureManager/TextureManager.h"
#include "../../Player/Player.h"

OxygenTank::OxygenTank(SharedContext *context)
    : Collectable(context)
{
    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("collectable-oxygen"));

    const auto sprite_scale_x = TileMap::getTileSize() / sprite_size.x;
    const auto sprite_scale_y = TileMap::getTileSize() / sprite_size.y;
    m_sprite.setScale(sprite_scale_x, sprite_scale_y);
}


void OxygenTank::update(float dt) {
    Collectable::update(dt);
}

void OxygenTank::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    Collectable::draw(target, states);

    // Debug Bounding Box
    if (m_context->debug_mode) {
        sf::RectangleShape rect;
        auto bounds = m_sprite.getGlobalBounds();
        rect.setSize({bounds.width, bounds.height});
        rect.setPosition({bounds.left, bounds.top});
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(sf::Color::Magenta);
        rect.setOutlineThickness(2.f);
        target.draw(rect, states);
    }
}


void OxygenTank::onPickup(Player *player) {
    if (!isCollected()) {
        std::cout << "OxygenTank::onPickup" << std::endl;
        if (player->canPickupOxygen()) {
            player->changeOxygen(oxygen_amount);
            collect();
        } else {
            // Todo: Add an error here
        }
    }

}





