//
// Created by Harry Skerritt on 21/03/2026.
//

#include "AlienEnemy.h"

#include "../../../Managers/SharedContext.h"
#include "../../../Managers/TextureManager/TextureManager.h"
#include "../../Player/Player.h"

AlienEnemy::AlienEnemy(SharedContext *context, TileMap *tile_map)
    : EnemyObject(context, tile_map)
{
    // --- Setup Textures ---
    setTexture(m_context->textures->getTexture("enemy-alien"));
    m_sprite.setTextureRect(sf::IntRect(0, 0, sprite_size.x, sprite_size.y));
    player_scale.x = TileMap::getTileSize() / sprite_size.x;
    player_scale.y = TileMap::getTileSize() / sprite_size.x;
    m_sprite.setScale(player_scale);

    animator.play("idle-front");

    // Enemy Specific - Aliens can shoot but are weak
    setAttackRange(5.0f);
    setDetectionRange(25.0f);
    setHealth(75.0f);
}

void AlienEnemy::update(float dt) {
    EnemyObject::update(dt);
    m_attack_timer -= dt;

    for (auto& bullet : bullets) {
        bullet.update(dt);

        sf::Vector2f bullet_world_pos = bullet.getPosition();
        sf::Vector2i grid_pos = m_context->tilemap->worldToGrid(bullet_world_pos);

        if (m_context->tilemap->inBounds(grid_pos.x, grid_pos.y)) {
            if (m_context->tilemap->getTile(grid_pos.x, grid_pos.y)->is_solid) {
                bullet.setDead();
            }
        }

        if (bullet.getGlobalBounds().intersects(m_context->player->getGlobalBounds())) {
            m_context->player_hit_by_bullet = true;
        }
    }

    std::erase_if(bullets,[](const Bullet& b) { return b.isDead(); });
}

void AlienEnemy::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    EnemyObject::draw(target, states);

    // Bullets
    for (auto& bullet : bullets) {
        target.draw(bullet, states);
    }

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

void AlienEnemy::attack() {
    if (m_attack_timer <= 0.0f) {
        // Attack
        auto target_pos = movement_target->getGridPos();
        auto aim_offset = sf::Vector2i((rand() % 3) - 1, (rand() % 3) - 1);
        auto bullet_target = target_pos + aim_offset;
        auto bullet_target_w = TileMap::mapGridToWorld(bullet_target, m_context->tilemap_size);

        bullets.push_back(Bullet(getSpritePos(), bullet_target_w, m_context));

        m_attack_timer = m_attack_cooldown;
    }
}



