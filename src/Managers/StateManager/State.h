//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef STATE_H
#define STATE_H
#pragma once

#include <SFML/Graphics.hpp>


class State {
public:
    virtual ~State() = default;

    // Game Loop
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

    // Events
    virtual void handleKey(sf::Keyboard::Key key, float dt) = 0;
    virtual void handleMouseButtons(const sf::Event& event) = 0;
    virtual void handleMouseMove(int x, int y) = 0;
    virtual void handleMouseScrolled(float delta) = 0;
    virtual void handleResize(float width, float height) = 0;
};



#endif //STATE_H
