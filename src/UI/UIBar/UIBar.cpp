//
// Created by Harry Skerritt on 16/03/2026.
//

#include "UIBar.h"

#include <iostream>


UIBar::UIBar(sf::Vector2f size) {

    m_bar_outline.setPointCount(4);
    m_bar_outline.setFillColor(sf::Color::Transparent);
    m_bar_outline.setOutlineColor(m_outline_colour);
    m_bar_outline.setOutlineThickness(m_outline_thickness);
    m_bar_outline.setPosition({ 0.0f, 0.0f });

    m_bar_fill.setPointCount(4);
    m_bar_fill.setFillColor(m_bar_fill_colour);
    m_bar_fill.setPosition({ 0.0f, 0.0f });

    setOrigin(0.0f, 0.0f);
    setSize(size);
}


void UIBar::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();

    target.draw(m_bar_outline, states);
    target.draw(m_bar_fill, states);
    target.draw(m_bar_icon, states);
}


// --- Getters ---
sf::FloatRect UIBar::getGlobalBounds() const {
    const sf::FloatRect actual_bounds = getTransform().transformRect(m_bar_outline.getGlobalBounds());
    return actual_bounds;
}

// --- Setters ---
void UIBar::setSize(sf::Vector2f size) {
    m_size = size;

    float slant = size.y * 0.5f;

    // Outline
    m_bar_outline.setPoint(0, { 0.0f, 0.0f });
    m_bar_outline.setPoint(1, { m_size.x, 0.0f });
    m_bar_outline.setPoint(2, { m_size.x - slant, m_size.y });
    m_bar_outline.setPoint(3, { 0.0f, m_size.y });

    // Fille
    m_bar_fill.setPoint(0, { 0.0f, 0.0f });
    m_bar_fill.setPoint(1, { m_size.x, 0.0f });
    m_bar_fill.setPoint(2, { m_size.x - slant, m_size.y });
    m_bar_fill.setPoint(3, { 0.0f, m_size.y });

    // Icon
    m_bar_icon_size = {
        (size.y / 3.0f) * 3.0f,
        (size.y / 3.0f) * 3.0f
    };

    m_bar_icon.setPosition({
        (size.y / 3.0f),
        2
    });


}


void UIBar::setOutlineColour(const sf::Color colour) {
    m_outline_colour = colour;
    m_bar_outline.setOutlineColor(colour);
}

void UIBar::setOutlineThickness(const float thickness) {
    m_outline_thickness = thickness;
    m_bar_outline.setOutlineThickness(thickness);
}

void UIBar::setBackgroundColour(const sf::Color colour) {
    m_background_colour = colour;
    m_bar_outline.setFillColor(m_background_colour);
}

void UIBar::setGradientTexture(sf::Texture *texture) {
    m_gradient_texture = texture;
    m_gradient_texture->setRepeated(false);
    m_bar_fill.setTexture(m_gradient_texture);
    setSize(m_size);
}

void UIBar::setGradientColour(const sf::Color colour) {
    m_outline_colour = colour;
    m_bar_fill.setFillColor(colour);
}

void UIBar::setIconTexture(sf::Texture *texture) {
    m_icon_texture = texture;
    m_bar_icon.setTexture(*m_icon_texture);

    const auto scale_x = m_bar_icon_size.x / static_cast<float>(m_icon_texture->getSize().x);
    const auto scale_y = m_bar_icon_size.y / static_cast<float>(m_icon_texture->getSize().y);
    m_bar_icon.setScale(scale_x, scale_y);
}


void UIBar::setFillPercent(float percent) {
    if (percent > 1.0f) percent /= 100.0f; // Handle 0-100 or 0-1
    percent = std::clamp(percent, 0.0f, 1.0f);

    float current_width = m_size.x * percent;
    const float slant = m_size.y * 0.5f;

    m_bar_fill.setPoint(1, { current_width, 0.0f });
    m_bar_fill.setPoint(2, { current_width - slant, m_size.y });

    m_bar_fill.setTextureRect({
        0,
        0,
        static_cast<int>(current_width),
        static_cast<int>(m_size.y)
    });
}
