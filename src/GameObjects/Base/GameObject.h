//
// Created by Harry Skerritt on 17/02/2026.
//

#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../../World/Tilemap/TileMap.h"

struct SharedContext; // Forward dec

enum class Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NEUTRAL
};


class GameObject : public sf::Drawable, public sf::Transformable {

// Funcs
public:
    explicit GameObject(SharedContext* context);
    ~GameObject() override = default;

    virtual void update(float dt);

    void setGridPos(const sf::Vector2i& pos);
    void setWorldPos(const sf::Vector2f& pos);

    bool isVisible() const { return is_visible; }
    void setVisible(const bool visible) { is_visible = visible; }

    void setTexture(sf::Texture* texture);

    void setSpriteSize(float sprite_width, float sprite_height) { sprite_size = {sprite_width, sprite_height}; }

    sf::Vector2f getWorldPos() const { return m_world_pos; }
    sf::Vector2i getGridPos() const { return m_grid_pos; }

    sf::FloatRect getGlobalBounds() const;

    sf::Vector2f getSpritePos() const { return m_sprite.getPosition(); }


protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
protected:
    SharedContext* m_context;
    sf::Vector2i m_grid_pos;
    sf::Vector2f m_world_pos;

    sf::Sprite m_sprite;
    sf::Texture* m_texture = nullptr;

    sf::Vector2f sprite_size = { 64.0f, 64.0f };

    Direction m_direction = Direction::NEUTRAL;

    bool is_visible = true;

};



#endif //GAMEOBJECT_H
