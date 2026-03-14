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

    void handleHover(const sf::RenderWindow& window, const sf::View* view = nullptr);

    void handleEvents(const sf::Event &event) override;

    sf::FloatRect getGlobalBounds() const override;

    void setSize(sf::Vector2f size);
    void setFillColour(sf::Color colour, sf::Color hovered_colour = sf::Color::Transparent);
    void setOutlineColour(sf::Color colour, sf::Color hovered_colour = sf::Color::Transparent);
    void setTextColour(sf::Color colour, sf::Color hovered_colour = sf::Color::Transparent);
    void setOutlineThickness(float thickness);

    void setText(const std::string& text);
    void setTextSize(float size);
    void setFont(sf::Font* font);

    bool isHovered() const { return m_is_hovered; }
    bool isEnabled() const { return m_is_enabled; }

    void setEnabled(const bool enabled) { m_is_enabled = enabled; }

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

private:
    void handleEnabledCheck();

// Vars
private:
    bool m_is_hovered = false;
    bool m_is_enabled = true;

    // Main Shape
    sf::ConvexShape m_button_background;
    sf::Vector2f m_size;

    // Colours
    sf::Color m_background_colour = sf::Color::White;
    sf::Color m_hover_colour = sf::Color::White;

    sf::Color m_outline_colour = sf::Color::Transparent;
    sf::Color m_outline_hovered_colour = sf::Color::Transparent;

    sf::Color m_text_colour = sf::Color::Black;
    sf::Color m_text_hovered_colour = sf::Color::Black;

    float m_outline_thickness = 2.0f;

    // Text
    sf::Text m_label;
    std::string m_text = "Button";
    unsigned int m_text_size = 32;
    sf::Font* m_font = nullptr;

};



#endif //MENUBUTTON_H
