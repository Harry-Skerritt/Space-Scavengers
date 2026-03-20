//
// Created by Harry Skerritt on 19/03/2026.
//

#include "ItemSlot.h"

#include <iostream>

ItemSlot::ItemSlot(sf::Vector2f size) {
    m_background.setSize(size);
    m_background.setFillColor(sf::Color(100, 100, 100, 100));
    m_background.setOutlineColor(sf::Color::Transparent);
    m_background.setOutlineThickness(2);

    m_amount_text.setCharacterSize(m_text_size);
    m_amount_text.setFillColor(sf::Color::White);
    m_amount_text.setString("x 0");
    setSize(size);
}

void ItemSlot::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();

    target.draw(m_background, states);
    target.draw(m_icon, states);
    target.draw(m_amount_text, states);
}


// --- Getters ---
sf::FloatRect ItemSlot::getGlobalBounds() const {
    const sf::FloatRect actual_bounds = getTransform().transformRect(m_background.getGlobalBounds());
    return actual_bounds;
}

// --- Setters ---
void ItemSlot::setSize(sf::Vector2f size) {
    m_size = size;
    m_background.setSize(size);
    updateLayout();
}

void ItemSlot::setFont(sf::Font *font) {
    m_font = font;
    m_amount_text.setFont(*m_font);
    updateLayout();
}

void ItemSlot::setIconTexture(sf::Texture *texture) {
    m_texture = texture;
    m_icon.setTexture(*m_texture);
    updateLayout();
}

void ItemSlot::setTextColour(const sf::Color &colour) {
    m_colour = colour;
    m_amount_text.setFillColor(colour);
}

void ItemSlot::setTextSize(const unsigned int size) {
    m_text_size = size;
    m_amount_text.setCharacterSize(m_text_size);
    updateLayout();
}

void ItemSlot::setItemAmount(int amount) {
    m_amount = amount;
    m_amount_text.setString("x" + std::to_string(m_amount));
}

// --- Private ---
void ItemSlot::updateLayout() {
    if (m_texture) {
        const float texture_height = static_cast<float>(m_texture->getSize().y);
        const float scale = (m_size.y - 10.0f) / texture_height;
        m_icon.setScale(scale, scale);
    }

    m_icon.setPosition(0, 0);
    m_background.setPosition(0, -5.0f);

    const float icon_width = m_icon.getGlobalBounds().width;
    const float text_x = icon_width + 10.0f;

    const sf::FloatRect text_bounds = m_amount_text.getLocalBounds();
    const float text_y = m_size.y - text_bounds.height - text_bounds.top - 15.0f;

    m_amount_text.setPosition(text_x, text_y);
}



