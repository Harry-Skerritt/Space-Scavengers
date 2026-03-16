//
// Created by Harry Skerritt on 16/03/2026.
//

#ifndef UIBAR_H
#define UIBAR_H
#pragma once
#include "../Base/UIElement.h"


class UIBar : public UIElement {
// Funcs
public:

    explicit  UIBar(sf::Vector2f size = { 300.0f, 30.0f });

    sf::FloatRect getGlobalBounds() const override;

    void setSize(sf::Vector2f size);

    void setOutlineColour(sf::Color colour);
    void setOutlineThickness(float thickness);

    void setGradientTexture(sf::Texture* texture);
    void setGradientColour(sf::Color colour);
    void setFillPercent(float percent);


protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;


// Vars
private:
    sf::Vector2f m_size;

    // Main Shape
    sf::ConvexShape m_bar_outline;
    sf::Color m_outline_colour = sf::Color::Red;
    float m_outline_thickness = 2.0f;

    // Gradient Fill
    sf::Texture* m_gradient_texture = nullptr;
    sf::ConvexShape m_bar_fill;
    sf::Color m_bar_fill_colour = sf::Color::White;

};



#endif //UIBAR_H
