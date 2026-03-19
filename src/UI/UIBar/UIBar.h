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

    void setBackgroundColour(sf::Color colour);

    void setGradientTexture(sf::Texture* texture);
    void setGradientColour(sf::Color colour);

    void setIconTexture(sf::Texture* texture);

    void setFillPercent(float percent);


protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;


// Vars
private:
    sf::Vector2f m_size;

    // Main Shape
    sf::ConvexShape m_bar_outline;
    sf::Color m_outline_colour = sf::Color::Red;
    sf::Color m_background_colour = sf::Color::Transparent;
    float m_outline_thickness = 2.0f;

    // Gradient Fill
    sf::Texture* m_gradient_texture = nullptr;
    sf::ConvexShape m_bar_fill;
    sf::Color m_bar_fill_colour = sf::Color::White;

    // Bar Icon
    sf::Sprite m_bar_icon;
    sf::Texture* m_icon_texture = nullptr;
    sf::Vector2f m_bar_icon_size;

};



#endif //UIBAR_H
