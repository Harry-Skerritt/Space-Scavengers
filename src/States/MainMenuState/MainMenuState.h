//
// Created by Harry on 09/03/2026.
//

#ifndef TOPDOWNSFML_MAINMENUSTATE_H
#define TOPDOWNSFML_MAINMENUSTATE_H

#include <SFML/Graphics.hpp>

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"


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

// Vars
private:
    SharedContext* m_context;

    // Background Shader
    sf::Shader m_main_menu_shader;
    sf::RectangleShape m_background;
    float m_elapsed_time;

    // Background screen dim
    sf::RectangleShape m_background_shadow;
    sf::Color m_background_color = sf::Color(0, 0, 0, 100);

};


#endif //TOPDOWNSFML_MAINMENUSTATE_H