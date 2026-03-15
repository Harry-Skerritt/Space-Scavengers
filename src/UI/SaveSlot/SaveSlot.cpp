//
// Created by Harry Skerritt on 15/03/2026.
//

#include "SaveSlot.h"

#include "../../Tools.h"

SaveSlot::SaveSlot(sf::Vector2f size) {
    // Init Background
    m_slot_background.setPointCount(5);
    m_slot_background.setFillColor(m_background_colour);
    m_slot_background.setOutlineColor(m_outline_colour);
    m_slot_background.setOutlineThickness(m_outline_thickness);

    // Text
    m_slot_name_text.setString(Tools::stringToLower(m_slot_name));
    m_date_created_text.setString("Date Created: " + m_date_created);
    m_last_played_text.setString("Last Played: " + m_last_played);

    // Play Button
    m_play_button.setString("play");

    setSize(size);
}

void SaveSlot::handleHover(const sf::RenderWindow &window, const sf::View *view) {
    sf::View main_view;
    if (view != nullptr) {
        main_view = *view;
    }

    sf::Vector2i mouse_pos = sf::Mouse::getPosition(window);
    sf::Vector2f world_pos = window.mapPixelToCoords(mouse_pos, main_view);

    sf::FloatRect play_bounds = getTransform().transformRect(m_play_button.getGlobalBounds());

    if (isMouseOver(world_pos)) {
        m_is_hovered = true;
        m_slot_background.setFillColor(m_hover_colour);
        m_slot_background.setOutlineColor(m_outline_hovered_colour);

        if (play_bounds.contains(world_pos)) {
            m_is_play_hovered = true;
            m_play_button.setFillColor(m_text_hovered_colour);
        } else {
            m_is_play_hovered = false;
            m_play_button.setFillColor(m_text_colour);
        }
    }
    else {
        m_is_hovered = false;
        m_is_play_hovered = false;
        m_slot_background.setFillColor(m_background_colour);
        m_slot_background.setOutlineColor(m_outline_colour);
        m_play_button.setFillColor(m_text_colour);
    }
}


void SaveSlot::handleEvents(const sf::Event &event) {

}

void SaveSlot::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();


    target.draw(m_slot_background, states);
    target.draw(m_slot_name_text, states);
    target.draw(m_date_created_text, states);
    target.draw(m_last_played_text, states);
    target.draw(m_play_button, states);
}


// --- Getters ---
sf::FloatRect SaveSlot::getGlobalBounds() const {
    const sf::FloatRect actual_bounds = getTransform().transformRect(m_slot_background.getGlobalBounds());
    return actual_bounds;
}

// --- Setters ---
void SaveSlot::setSize(sf::Vector2f size) {
    m_size = size;
    float slant = size.y * 0.5f;

    m_slot_background.setPoint(0, {0.0f, 0.0f});
    m_slot_background.setPoint(1, {m_size.x, 0.0f});
    m_slot_background.setPoint(2, {m_size.x, (m_size.y / 2.0f)});
    m_slot_background.setPoint(3, {(m_size.x - slant), m_size.y});
    m_slot_background.setPoint(4, { 0.0f, m_size.y});

    // Text
    m_slot_name_text.setPosition(size.y / 10.0f, size.y / 10.0f);
    m_slot_name_text.setCharacterSize(size.y / 5.0f);
    m_slot_name_text.setFillColor(sf::Color::White);

    m_date_created_text.setPosition(size.y / 10.0f, size.y / 2.0f);
    m_date_created_text.setCharacterSize(size.y / 5.0f);
    m_date_created_text.setFillColor(m_subtext_colour);

    m_last_played_text.setPosition(size.y / 10.0f, size.y * 0.7f);
    m_last_played_text.setCharacterSize(size.y / 5.0f);
    m_last_played_text.setFillColor(m_subtext_colour);


    // Play Button
    m_play_button.setPosition(size.x * 0.72f, size.y / 10.0f);
    m_play_button.setCharacterSize(size.y * 0.3f);

}

void SaveSlot::setFillColour(const sf::Color colour, const sf::Color hovered_colour) {
    if (hovered_colour == sf::Color::Transparent) {
        m_hover_colour = colour;
    } else {
        m_hover_colour = hovered_colour;
    }

    m_background_colour = colour;
    m_slot_background.setFillColor(colour);
}

void SaveSlot::setOutlineColour(const sf::Color colour, const sf::Color hovered_colour) {
    if (hovered_colour == sf::Color::Transparent) {
        m_outline_hovered_colour = colour;
    } else {
        m_outline_hovered_colour = hovered_colour;
    }

    m_outline_colour = colour;
    m_slot_background.setOutlineColor(colour);
}

void SaveSlot::setPlayTextColour(const sf::Color colour, const sf::Color hovered_colour) {
    if (hovered_colour == sf::Color::Transparent) {
        m_text_hovered_colour = colour;
    } else {
        m_text_hovered_colour = hovered_colour;
    }

    m_text_colour = colour;
    m_play_button.setFillColor(colour);
}

void SaveSlot::setOutlineThickness(const float thickness) {
    m_outline_thickness = thickness;
    m_slot_background.setOutlineThickness(thickness);
}

void SaveSlot::setFont(sf::Font* main_font, sf::Font* secondary_font) {
    m_main_font = main_font;
    m_secondary_font = secondary_font;

    m_slot_name_text.setFont(*main_font);
    m_date_created_text.setFont(*secondary_font);
    m_last_played_text.setFont(*secondary_font);

    m_play_button.setFont(*main_font);
}

void SaveSlot::setSlotName(const std::string &name) {
    m_slot_name = name;
    m_slot_name_text.setString(Tools::stringToLower(m_slot_name));
}

void SaveSlot::setDateCreated(const std::string &date) {
    m_date_created = date;
    m_date_created_text.setString("Date Created: " + m_date_created);

}

void SaveSlot::setLastPlayed(const std::string &last_played) {
    m_last_played = last_played;
    m_last_played_text.setString("Last Played: " + m_last_played);

}







