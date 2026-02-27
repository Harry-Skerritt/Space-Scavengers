//
// Created by Harry Skerritt on 17/02/2026.
//

#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../World/Tilemap/TileMap.h"
#include "../Managers/SharedContext.h"


class GameObject : public sf::Drawable, public sf::Transformable {

// Funcs
public:
    explicit GameObject(SharedContext* context);
    ~GameObject() override = default;

    virtual void init();
    virtual void update(float dt, const TileMap& tile_map);

    void setGridPos(const sf::Vector2i& pos);
    void setWorldPos(const sf::Vector2f& pos);

    bool isVisible() const { return is_visible; }
    void setVisible(const bool visible) { is_visible = visible; }

    void setTexture(sf::Texture* texture);


protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

// Vars
protected:
    SharedContext* m_context;
    sf::Vector2i m_grid_pos;
    sf::Vector2f m_world_pos;

    sf::Sprite m_sprite;
    sf::Texture* m_texture;

    bool is_visible = true;


};



#endif //GAMEOBJECT_H
