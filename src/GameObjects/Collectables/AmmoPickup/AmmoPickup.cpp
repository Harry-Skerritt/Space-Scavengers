//
// Created by Harry Skerritt on 19/03/2026.
//

#include "AmmoPickup.h"
#include "../../../Managers/SharedContext.h"
#include "../../../Managers/TextureManager/TextureManager.h"
#include "../../Player/Player.h"

AmmoPickup::AmmoPickup(SharedContext *context)
    : Collectable(context)
{
    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("collectable-ammo"));

    const auto sprite_scale_x = TileMap::getTileSize() / sprite_size.x;
    const auto sprite_scale_y = TileMap::getTileSize() / sprite_size.y;
    m_sprite.setScale(sprite_scale_x, sprite_scale_y);
}


void AmmoPickup::update(float dt) {
    Collectable::update(dt);
}

void AmmoPickup::draw(sf::RenderTarget &target, sf::RenderStates states) const {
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


void AmmoPickup::onPickup(Player *player) {
    if (!isCollected()) {
        std::cout << "AmmoPickup::onPickup" << std::endl;
        if (player->canPickupAmmo()) {
            player->changeAmmo(ammo_amount);
            collect();
        } else {
            // Todo: Add an error here
        }
    }

}