//
// Created by Harry on 09/03/2026.
//

#ifndef TOPDOWNSFML_MAINMENUSTATE_H
#define TOPDOWNSFML_MAINMENUSTATE_H

#include <SFML/Graphics.hpp>

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"
#include "../../UI/MenuButton/MenuButton.h"
#include "../../UI/TitleText/TitleText.h"
#include "../../World/Camera.h"


class MainMenuState : public State {

// Funcs
public:
    explicit MainMenuState(SharedContext* context);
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
    void setupLogo();
    void setupButtons();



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

    // Logo
    sf::Sprite m_logo_sprite;
    TitleText m_title;

    // Buttons
    MenuButton m_new_game_button;
    sf::Vector2f m_new_game_size = { 400.0f, 60.0f };

    MenuButton m_load_game_button;
    sf::Vector2f m_load_game_size = { 350.0f, 55.0f };

    MenuButton m_quit_button;
    sf::Vector2f m_quit_button_size = m_load_game_size; //{ 230.0f, 45.0f };



};


#endif //TOPDOWNSFML_MAINMENUSTATE_H