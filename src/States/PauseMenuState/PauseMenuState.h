//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef PAUSEMENUSTATE_H
#define PAUSEMENUSTATE_H
#pragma once

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"
#include "../../UI/MenuButton/MenuButton.h"
#include "../../UI/TitleText/TitleText.h"
#include "../../World/Camera.h"


class PauseMenuState : public State {
// Funcs
public:
    explicit PauseMenuState(SharedContext* context);
    void update(float dt) override;
    void render (sf::RenderWindow &window) override;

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
    void exitState() const;

// Vars
private:
    SharedContext* m_context;
    Camera m_camera;
    CursorState m_incoming_cursor;

    // Background Shader
    sf::Shader* m_pause_shader = nullptr;
    sf::RectangleShape m_background;
    float m_elapsed_time;

    // Background screen dim
    sf::RectangleShape m_background_shadow;
    sf::Color m_background_color = sf::Color(0, 0, 0, 100);

    // Title
    TitleText m_title;
    sf::ConvexShape m_left_banner;
    sf::ConvexShape m_right_banner;

    // Buttons
    sf::Vector2f m_button_size = { 400.0f, 60.0f };
    MenuButton m_resume_button;
    MenuButton m_save_button;
    MenuButton m_menu_button;
};



#endif //PAUSEMENUSTATE_H
