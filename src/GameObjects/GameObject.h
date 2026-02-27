//
// Created by Harry Skerritt on 17/02/2026.
//

#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#pragma once

#include <SFML/Graphics.hpp>


class GameObject : public sf::Drawable, public sf::Transformable {

// Funcs
public:
    virtual ~GameObject() = default;

    virtual void init();
    virtual void update(float dt);

protected:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;



};



#endif //GAMEOBJECT_H
