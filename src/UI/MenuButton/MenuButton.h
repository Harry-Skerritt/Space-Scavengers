//
// Created by Harry Skerritt on 14/03/2026.
//

#ifndef MENUBUTTON_H
#define MENUBUTTON_H
#include "../UIElement.h"


class MenuButton : public UIElement {
// Funcs
public:
    explicit MenuButton(sf::Vector2f size = {200.f, 100.0f});

    void update(float dt) override;

    void handleEvents(const sf::Event &event) override;

    sf::FloatRect getGlobalBounds() const override;

    void setSize(sf::Vector2f size);
    void setFillColour(sf::Color colour);
    void setOutlineColour(sf::Color colour);
    void setOutlineThickness(float thickness);

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;


// Vars
private:
    // Main Shape
    sf::ConvexShape m_button_background;
    sf::Vector2f m_size;

    // Colours
    sf::Color m_background_colour = sf::Color::White;
    sf::Color m_outline_colour = sf::Color::Transparent;

    float m_outline_thickness = 2.0f;

};



#endif //MENUBUTTON_H
