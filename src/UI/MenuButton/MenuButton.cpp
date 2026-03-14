//
// Created by Harry Skerritt on 14/03/2026.
//

#include "MenuButton.h"

MenuButton::MenuButton(const sf::Vector2f size) {
    // Init Background
    m_button_background.setPointCount(6);
    m_button_background.setFillColor(m_background_colour);
    m_button_background.setOutlineColor(m_outline_colour);
    m_button_background.setOutlineThickness(m_outline_thickness);

    // Init Text
    m_label.setString(m_text);
    m_label.setCharacterSize(m_text_size);

    setSize(size);
}

void MenuButton::handleHover(const sf::RenderWindow &window, const sf::View *view) {
    if (!m_is_enabled) {
        handleEnabledCheck();
        return;
    }

    sf::View main_view;
    if (view != nullptr) {
         main_view = *view;
    }

    sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
    sf::Vector2f world_pos = window.mapPixelToCoords(mouse_pos, main_view);

    if (isMouseOver(world_pos)) {
        m_is_hovered = true;
        m_button_background.setFillColor(m_hover_colour);
        m_button_background.setOutlineColor(m_outline_hovered_colour);
        m_label.setFillColor(m_text_hovered_colour);
    } else {
        m_button_background.setFillColor(m_background_colour);
        m_button_background.setOutlineColor(m_outline_colour);
        m_label.setFillColor(m_text_colour);
        m_is_hovered = false;
    }
}



void MenuButton::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();


    target.draw(m_button_background, states);
    target.draw(m_label, states);
}

sf::FloatRect MenuButton::getGlobalBounds() const {
    const sf::FloatRect actual_bounds = getTransform().transformRect(m_button_background.getGlobalBounds());
    return actual_bounds;
}

// --- Events ---
void MenuButton::handleEvents(const sf::Event &event) {
    if (!m_is_enabled) return;
}



// --- Setters ---
void MenuButton::setSize(const sf::Vector2f size) {
    m_size = size;
    float slant = size.y * 0.25f;

    m_button_background.setPoint(0, {0.0f, 0.0f});
    m_button_background.setPoint(1, { slant, -slant});
    m_button_background.setPoint(2, { m_size.x, -slant});
    m_button_background.setPoint(3, { m_size.x, (m_size.y - slant)});
    m_button_background.setPoint(4, { (m_size.x - slant), m_size.y});
    m_button_background.setPoint(5, { 0.0f, m_size.y});

    // Text Pos
    const sf::Vector2f background_centre(m_size.x / 2.0f, (m_size.y - slant) / 2.0f);

    const sf::FloatRect text_rect = m_label.getLocalBounds();
    m_label.setOrigin(
        text_rect.left + text_rect.width / 2.0f,
        text_rect.top  + text_rect.height / 2.0f
    );


    m_label.setPosition(background_centre);
}

void MenuButton::setFillColour(const sf::Color colour, const sf::Color hovered_colour) {
    if (hovered_colour == sf::Color::Transparent) {
        m_hover_colour = colour;
    } else {
        m_hover_colour = hovered_colour;
    }

    m_background_colour = colour;
    m_button_background.setFillColor(colour);
}

void MenuButton::setOutlineColour(const sf::Color colour, const sf::Color hovered_colour) {
    if (hovered_colour == sf::Color::Transparent) {
        m_outline_hovered_colour = colour;
    } else {
        m_outline_hovered_colour = hovered_colour;
    }

    m_outline_colour = colour;
    m_button_background.setOutlineColor(colour);
}

void MenuButton::setTextColour(const sf::Color colour, const sf::Color hovered_colour) {
    if (hovered_colour == sf::Color::Transparent) {
        m_text_hovered_colour = colour;
    } else {
        m_text_hovered_colour = hovered_colour;
    }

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
    m_text_size = static_cast<unsigned int>(size);
    m_label.setCharacterSize(m_text_size);
}

void MenuButton::setFont(sf::Font *font) {
    m_font = font;
    m_label.setFont(*m_font);
}


// --- Private ---
void MenuButton::handleEnabledCheck() {
    if (m_is_enabled) return;

    if (m_button_background.getFillColor() != sf::Color::Transparent)
        m_button_background.setFillColor(sf::Color(175, 175, 175, 100));

    if (m_button_background.getOutlineColor() != sf::Color::Transparent)
        m_button_background.setOutlineColor(sf::Color(175, 175, 175, 100));

    if (m_label.getFillColor() != sf::Color::Transparent)
        m_label.setFillColor(sf::Color(175, 175, 175, 100));
}






