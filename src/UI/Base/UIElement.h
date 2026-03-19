//
// Created by Harry Skerritt on 14/03/2026.
//

#ifndef UIELEMENT_H
#define UIELEMENT_H
#pragma once

#include <SFML/Graphics.hpp>

class UIElement : public sf::Drawable, public sf::Transformable {
public:
    ~UIElement() override = default;

    virtual void handleEvents(const sf::Event& event) {};
    virtual void update(float dt) {}

protected:
    bool isMouseOver(sf::Vector2f mouse_pos) const;

    virtual sf::FloatRect getGlobalBounds() const = 0;

};



#endif //UIELEMENT_H
