//
// Created by Harry Skerritt on 14/03/2026.
//

#include "MenuButton.h"

MenuButton::MenuButton(const sf::Vector2f size) {
    m_button_background.setPointCount(6);
    m_button_background.setFillColor(m_background_colour);
    m_button_background.setOutlineColor(m_outline_colour);
    m_button_background.setOutlineThickness(m_outline_thickness);
    setSize(size);
}

void MenuButton::update(float dt) {

}

void MenuButton::handleEvents(const sf::Event &event) {

}

void MenuButton::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();
    target.draw(m_button_background, states);
}

sf::FloatRect MenuButton::getGlobalBounds() const {
    return sf::FloatRect(m_button_background.getGlobalBounds());
}


// Setters
void MenuButton::setSize(const sf::Vector2f size) {
    m_size = size;
    float slant = size.y * 0.25f;

    m_button_background.setPoint(0, {0.0f, 0.0f});
    m_button_background.setPoint(1, { slant, -slant});
    m_button_background.setPoint(2, { m_size.x, -slant});
    m_button_background.setPoint(3, { m_size.x, (m_size.y - slant)});
    m_button_background.setPoint(4, { (m_size.x - slant), m_size.y});
    m_button_background.setPoint(5, { 0.0f, m_size.y});
}

void MenuButton::setFillColour(const sf::Color colour) {
    m_background_colour = colour;
    m_button_background.setFillColor(colour);
}

void MenuButton::setOutlineColour(const sf::Color colour) {
    m_outline_colour = colour;
    m_button_background.setOutlineColor(colour);
}

void MenuButton::setTextColour(const sf::Color colour) {
    m_text_colour = colour;
    m_label.setFillColor(colour);
}

void MenuButton::setOutlineThickness(const float thickness) {
    m_outline_thickness = thickness;
    m_button_background.setOutlineThickness(thickness);
}

void MenuButton::setText(const std::string& text) {
    m_text = text;
    m_label.setString(text);
}

void MenuButton::setTextSize(const float size) {
    m_text_size = size;
    m_label.setCharacterSize(static_cast<unsigned int>(size));
}

void MenuButton::setFont(sf::Font *font) {
    m_font = font;
    m_label.setFont(*m_font);
}






