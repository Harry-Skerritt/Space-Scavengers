//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef LOADGAMESTATE_H
#define LOADGAMESTATE_H

#include <SFML/Graphics.hpp>

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"
#include "../../UI/MenuButton/MenuButton.h"
#include "../../UI/SaveSlot/SaveSlot.h"
#include "../../World/Camera.h"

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
    sf::Sprite m_title;

    // Buttons
    MenuButton m_back_button;
    sf::Vector2f m_back_button_size = { 245.0f, 50.0f };

    // Save Slot
    sf::Vector2f m_slot_size = { 500.0f, 100.0f };
    SaveSlot save_slot;
};



#endif //LOADGAMESTATE_H
