//
// Created by Harry Skerritt on 15/03/2026.
//

#include "TitleText.h"

#include <complex>
#include <math.h>

TitleText::TitleText(const sf::Vector2f size) {
    setSize(size);

    m_bound_box.setFillColor(sf::Color::Transparent);
    m_bound_box.setOutlineColor(sf::Color::Transparent);
    m_bound_box.setOutlineThickness(1);

    m_main_text.setFillColor(m_main_colour);
    m_main_text.setString(m_string);
    m_main_text.setCharacterSize(m_character_size);
}


void TitleText::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();
    target.draw(m_bound_box, states);

    if (m_background_enabled && m_background_texture != nullptr) {
        target.draw(m_background, states);
    }

    if (m_is_shadow_enabled && !m_shadow_texts.empty()) {
        for (const auto& text : m_shadow_texts) {
            target.draw(text, states);
        }
    }

    target.draw(m_main_text, states);
}


// --- Getters ---
sf::FloatRect TitleText::getGlobalBounds() const {
    const sf::FloatRect actual_bounds = getTransform().transformRect(m_bound_box.getGlobalBounds());
    return actual_bounds;
}

// --- Setters ---
void TitleText::setSize(const sf::Vector2f size) {
    m_size = size;
    m_bound_box.setSize(m_size);

    if (m_background_texture != nullptr) {
        m_background.setTexture(*m_background_texture);
    }

}

void TitleText::setFont(sf::Font* font) {
    m_font = font;
    m_main_text.setFont(*font);
    setShadowFonts();
}

void TitleText::setCharacterSize(const unsigned int size) {
    m_character_size = size;
    m_main_text.setCharacterSize(size);
    setShadowCharSize();
}

void TitleText::setString(const std::string &text) {
    m_string = text;
    m_main_text.setString(text);

    setShadowString();
}

void TitleText::setMainColour(const sf::Color colour) {
    m_main_colour = colour;
    m_main_text.setFillColor(m_main_colour);
}

void TitleText::setShadowColour(const sf::Color colour) {
    m_shadow_colour = colour;
    setShadowColours();
}

void TitleText::setShadowCount(const int count) {
    m_shadow_count = count;
    m_shadow_texts.clear();

    for (int i = 0; i < m_shadow_count; i++) {
        sf::Text shadow(m_main_text);
        m_shadow_texts.push_back(shadow);
    }

    setShadowPositions();
    setShadowColours();
    setShadowString();
    setShadowCharSize();
}

void TitleText::setShadowOffset(const sf::Vector2f offset) {
    m_shadow_offset = offset;
    setShadowPositions();
}

void TitleText::setDebug(bool debug) {
    m_debug = debug;
    m_bound_box.setOutlineColor(sf::Color::Red);
}


// --- PRIVATE ---
void TitleText::setShadowFonts() {
    if (m_shadow_texts.empty() || m_shadow_count == 0) return;
    for (auto& text : m_shadow_texts) {
        text.setFont(*m_font);
    }
}

void TitleText::setShadowCharSize() {
    if (m_shadow_texts.empty() || m_shadow_count == 0) return;
    for (auto& text : m_shadow_texts) {
        text.setCharacterSize(m_character_size);
    }
}

void TitleText::setShadowString() {
    if (m_shadow_texts.empty() || m_shadow_count == 0) return;
    for (auto& text : m_shadow_texts) {
        text.setString(m_string);
    }
}

void TitleText::setShadowColours() {
    if (m_shadow_texts.empty() || m_shadow_count == 0) return;

    constexpr float start_alpha = 255.0f;
    constexpr float end_alpha = 25.0f;

    float alpha_step = 0.0f;
    if (m_shadow_count > 1) {
        alpha_step = (start_alpha - end_alpha) / static_cast<float>(m_shadow_count - 1);
    }

    for (int i = 0; i < m_shadow_texts.size(); ++i) {
        sf::Color colour = m_shadow_colour;

        const float alpha = start_alpha - (alpha_step * static_cast<float>(i));
        colour.a = static_cast<sf::Uint8>(alpha);

        m_shadow_texts[i].setFillColor(colour);
    }
}

void TitleText::setShadowPositions() {
    for (int i = 0; i < m_shadow_count; i++) {
        const auto multiplier = static_cast<float>(i + 1);

        m_shadow_texts.at(i).setPosition(
            m_main_text.getPosition().x + (m_shadow_offset.x * multiplier),
            m_main_text.getPosition().y + (m_shadow_offset.y * multiplier)
        );
    }
}






