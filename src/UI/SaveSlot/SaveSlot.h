//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef SAVESLOT_H
#define SAVESLOT_H
#pragma once

#include "../UIElement.h"
#include "../../Managers/SaveManager/SaveData.h"


class SaveSlot : public UIElement {
// Funcs
public:
    explicit SaveSlot(sf::Vector2f size = {500.f, 100.0f});

    void handleHover(const sf::RenderWindow& window, const sf::View* view = nullptr);

    void handleEvents(const sf::Event &event) override;

    sf::FloatRect getGlobalBounds() const override;

    void setSize(sf::Vector2f size);
    void setFillColour(sf::Color colour, sf::Color hovered_colour = sf::Color::Transparent);
    void setOutlineColour(sf::Color colour, sf::Color hovered_colour = sf::Color::Transparent);
    void setPlayTextColour(sf::Color colour, sf::Color hovered_colour = sf::Color::Transparent);
    void setOutlineThickness(float thickness);

    void setFont(sf::Font* main_font, sf::Font* secondary_font);
    void setSlotName(const std::string &name);
    void setDateCreated(const std::string &date);
    void setLastPlayed(const std::string &date);

    bool isHovered() const { return m_is_hovered; }
    bool isPlayHovered() const { return m_is_play_hovered; }

    void setSlotData(LoadData* data) { m_slot_data = data; }
    LoadData *getSlotData() { return m_slot_data; }

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

// Vars
private:
    bool m_is_hovered = false;
    bool m_is_play_hovered = false;

    // Main Shape
    sf::ConvexShape m_slot_background;
    sf::Vector2f m_size;

    // Colours
    sf::Color m_background_colour = sf::Color::White;
    sf::Color m_hover_colour = sf::Color::White;

    sf::Color m_outline_colour = sf::Color::Transparent;
    sf::Color m_outline_hovered_colour = sf::Color::Transparent;

    sf::Color m_text_colour = sf::Color::Black;
    sf::Color m_text_hovered_colour = sf::Color::Black;
    sf::Color m_subtext_colour = sf::Color(220, 220, 220, 255);

    float m_outline_thickness = 2.0f;

    // Text
    sf::Text m_slot_name_text;
    std::string m_slot_name = "Save Slot 1";

    sf::Text m_date_created_text;
    std::string m_date_created = "12-02-26";

    sf::Text m_last_played_text;
    std::string m_last_played = "20-03-26";

    // Play Button
    sf::Text m_play_button;

    sf::Font* m_main_font = nullptr;
    sf::Font* m_secondary_font = nullptr;


    // Data
    LoadData *m_slot_data = nullptr;

};



#endif //SAVESLOT_H
