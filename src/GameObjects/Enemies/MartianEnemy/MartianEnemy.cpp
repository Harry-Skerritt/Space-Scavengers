//
// Created by Harry Skerritt on 22/03/2026.
//

#include "MartianEnemy.h"

#include "../../../Managers/TextureManager/TextureManager.h"

MartianEnemy::MartianEnemy(SharedContext *context, TileMap *tile_map)
    : EnemyObject(context, tile_map)
{
    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("enemy-martian"));
    m_sprite.setTextureRect(sf::IntRect(0, 0, sprite_size.x, sprite_size.y));
    player_scale.x = TileMap::getTileSize() / sprite_size.x;
    player_scale.y = TileMap::getTileSize() / sprite_size.x;
    m_sprite.setScale(player_scale);

    animator.play("idle-front");

    // Enemy Specific - Martians can punch but are stronger
    setAttackRange(2.0f);
    setDetectionRange(15.0f);
    setHealth(100.0f);
}

void MartianEnemy::update(float dt) {
    EnemyObject::update(dt);
    m_attack_timer -= dt;
}

void MartianEnemy::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    EnemyObject::draw(target, states);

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

void MartianEnemy::attack() {
    if (m_attack_timer <= 0.0f) {
        // Attack

        if ((rand() % 100) < chance_of_hit) {
            m_context->player_hit_by_martian = true;
        }

        m_attack_timer = m_attack_cooldown;
    }
}



