//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef LOADGAMESTATE_H
#define LOADGAMESTATE_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"
#include "../../UI/MenuButton/MenuButton.h"
#include "../../UI/SaveSlot/SaveSlot.h"
#include "../../UI/TitleText/TitleText.h"
#include "../../World/Camera.h"

class SaveSlot; // Forward dec

class LoadGameState : public State {

// Funcs
public:
    explicit  LoadGameState(SharedContext* context);
    void update(float dt) override;
    void render(sf::RenderWindow &window) override;

    // Events
    void handleKey(sf::Keyboard::Key key, float dt) override;
    void handleMouseButtons(const sf::Event& event) override;
    void handleMouseMove(int x, int y) override;
    void handleMouseScrolled(float delta) override;
    void handleResize(float width, float height) override;


private:
    void setupBackgrounds();
    void setupTitle();
    void setupButtons();
    void setupSaveSlots();

    void loadSaveData();

// Vars
private:
    SharedContext* m_context;
    Camera m_camera;

    // Background Shader
    sf::Shader* m_main_menu_shader = nullptr;
    sf::RectangleShape m_background;
    float m_elapsed_time;

    // Background screen dim
    sf::RectangleShape m_background_shadow;
    sf::Color m_background_color = sf::Color(0, 0, 0, 100);

    // Title
    TitleText m_title;

    // Buttons
    MenuButton m_back_button;
    sf::Vector2f m_back_button_size = { 245.0f, 50.0f };

    // Save Slots
    sf::Vector2f m_slot_size = { 500.0f, 100.0f };
    std::vector<LoadData> m_saves;
    std::vector<std::unique_ptr<SaveSlot>> m_save_slots;

    // Save Slot Scrolling
    sf::View m_scroll_view;
    bool m_can_scroll = false;
    float m_scroll_pos = 0.0f;
    float m_scroll_speed = 40.0f;
    float m_max_scroll = 0.0f;
};



#endif //LOADGAMESTATE_H
