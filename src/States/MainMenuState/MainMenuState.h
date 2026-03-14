//
// Created by Harry on 09/03/2026.
//

#ifndef TOPDOWNSFML_MAINMENUSTATE_H
#define TOPDOWNSFML_MAINMENUSTATE_H

#include <SFML/Graphics.hpp>

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"
#include "../../UI/MenuButton/MenuButton.h"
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
    void positionBackgrounds();
    void positionButtons();
// Vars
private:
    SharedContext* m_context;
    Camera m_camera;

    // Background Shader
    sf::Shader m_main_menu_shader;
    sf::RectangleShape m_background;
    float m_elapsed_time;

    // Background screen dim
    sf::RectangleShape m_background_shadow;
    sf::Color m_background_color = sf::Color(0, 0, 0, 100);

    // Buttons
    sf::Vector2f m_button_size = { 300.0f, 60.0f };
    MenuButton m_play_button;

};


#endif //TOPDOWNSFML_MAINMENUSTATE_H