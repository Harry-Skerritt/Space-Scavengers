//
// Created by Harry Skerritt on 21/03/2026.
//

#include "AlienEnemy.h"

#include "../../Managers/SharedContext.h"
#include "../../Managers/TextureManager/TextureManager.h"

AlienEnemy::AlienEnemy(SharedContext *context, TileMap *tile_map)
    : EnemyObject(context, tile_map)
{
    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("enemy-alien"));
    player_scale.x = TileMap::getTileSize() / sprite_size.x;
    player_scale.y = TileMap::getTileSize() / sprite_size.x;
    m_sprite.setScale(player_scale);

    animator.play("idle-front");
}

void AlienEnemy::update(float dt) {
    EnemyObject::update(dt);
}

void AlienEnemy::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    EnemyObject::draw(target, states);

    // Debug Bounding Box
    if (m_context->debug_mode) {
        sf::RectangleShape rect;
        auto bounds = m_sprite.getGlobalBounds();
        rect.setSize({bounds.width, bounds.height});
        rect.setPosition({bounds.left, bounds.top});
        rect.setFillColor(sf::Color::Transparent);
        rect.setOutlineColor(sf::Color::Green);
        rect.setOutlineThickness(2.f);
        target.draw(rect, states);
    }
}



