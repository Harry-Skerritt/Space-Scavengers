//
// Created by Harry Skerritt on 19/03/2026.
//

#include "MedPack.h"

#include "../../../Managers/SharedContext.h"
#include "../../../Managers/TextureManager/TextureManager.h"
#include "../../Player/Player.h"

MedPack::MedPack(SharedContext *context)
    : Collectable(context)
{
    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("collectable-medpack"));

    const auto sprite_scale_x = TileMap::getTileSize() / sprite_size.x;
    const auto sprite_scale_y = TileMap::getTileSize() / sprite_size.y;
    m_sprite.setScale(sprite_scale_x, sprite_scale_y);
}


void MedPack::update(float dt) {
    Collectable::update(dt);
}

void MedPack::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    Collectable::draw(target, states);

    // Debug Bounding Box
    if (m_context->debug_mode) {
        sf::RectangleShape rect;
        auto bounds = m_sprite.getGlobalBounds();
        rect.setSize({bounds.width, bounds.height});
        rect.setPosition({bounds.left, bounds.top});
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(sf::Color::Yellow);
        rect.setOutlineThickness(2.f);
        target.draw(rect, states);
    }
}


void MedPack::onPickup(Player *player) {
    if (!isCollected()) {
        std::cout << "MedPack::onPickup" << std::endl;
        if (player->canPickupHealth()) {
            player->changeHealth(health_amount);
            collect();
        } else {
            // Todo: Add an error here
        }
    }


}