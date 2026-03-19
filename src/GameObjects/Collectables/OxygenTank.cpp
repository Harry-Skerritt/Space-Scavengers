//
// Created by Harry Skerritt on 19/03/2026.
//

#include "OxygenTank.h"

#include "../../Managers/SharedContext.h"
#include "../../Managers/TextureManager/TextureManager.h"

OxygenTank::OxygenTank(SharedContext *context)
    : Collectable(context)
{
    // --- Setup Textures ---
    const auto sprite_scale = TileMap::getTileSize() / sprite_size;
    setTexture(m_context->textures->getTexture("collectable-oxygen"));
    m_sprite.setScale(sprite_scale, sprite_scale);
    m_sprite.setOrigin(sprite_size / 2.0f, sprite_size);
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


void OxygenTank::onPickup(GameObject *object) {

}





