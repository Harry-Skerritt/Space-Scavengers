//
// Created by Harry on 09/03/2026.
//

#include "MainMenuState.h"

#include <iostream>

#include "../../Managers/SaveManager/SaveManager.h"
#include "../GameState/GameState.h"
#include "../LoadGameState/LoadGameState.h"
#include "../UIColourPalette.h"

MainMenuState::MainMenuState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f)
{
    m_main_menu_shader = m_context->shaders->getShader("main-menu-shader");

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::Static);

    const auto window_size = m_context->window->getSize();
    MainMenuState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));


    // Position Elements
    setupBackgrounds();
    setupLogo();
    setupButtons();
}


void MainMenuState::update(float dt) {
    m_elapsed_time += dt;

    m_new_game_button.handleHover(*m_context->window, m_camera.getCameraView());
    m_load_game_button.handleHover(*m_context->window, m_camera.getCameraView());
    m_quit_button.handleHover(*m_context->window, m_camera.getCameraView());
}

void MainMenuState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());
    m_main_menu_shader->setUniform("time", m_elapsed_time);
    window.draw(m_background, m_main_menu_shader);
    window.draw(m_background_shadow);

    //window.draw(m_logo_sprite);
    window.draw(m_title);

    window.draw(m_new_game_button);
    window.draw(m_load_game_button);
    window.draw(m_quit_button);
}

// --- Event Handlers ---
void MainMenuState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);

    setupBackgrounds();
    setupLogo();
    setupButtons();
}


void MainMenuState::handleKey(sf::Keyboard::Key key, float dt) {}

void MainMenuState::handleMouseButtons(const sf::Event &event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            if (m_new_game_button.isHovered()) {
                // New Game
                m_context->state_manager->pushState(std::make_unique<GameState>(m_context));
            } else if (m_load_game_button.isHovered()) {
                // Load Game
                m_context->state_manager->pushState(std::make_unique<LoadGameState>(m_context));
            } else if (m_quit_button.isHovered()) {
                // Quit
                m_context->window->close();
            }
        }
    }
}

void MainMenuState::handleMouseMove(int x, int y) {

}

void MainMenuState::handleMouseScrolled(float delta) {

}


// --- PRIVATE ---
void MainMenuState::setupBackgrounds() {
    auto window_size = m_context->window->getSize();

    // Shader Background
    m_background.setSize(static_cast<sf::Vector2f>(window_size));
    m_main_menu_shader->setUniform("resolution", m_background.getSize());

    // Background Dark
    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);
}

void MainMenuState::setupLogo() {
    m_logo_sprite.setTexture(*m_context->textures->getTexture("main-title"));
    m_logo_sprite.setPosition(
        m_context->window->getSize().x / 2.0f - m_logo_sprite.getGlobalBounds().width / 2.0f,
        0
    );

    m_title.setSize({ 700, 170 });
    m_title.setPosition(
        m_context->window->getSize().x / 2.0f - m_title.getGlobalBounds().width / 2.0f,
        m_title.getGlobalBounds().height / 5.0f
    );

    m_title.setFont(m_context->fonts->getFont("dream-mma"));
    m_title.setCharacterSize(40);
    m_title.setMainColour(UIPalette::title_main_colour);
    m_title.setShadowColour(UIPalette::title_shadow_colour);
    m_title.setShadowEnabled(true);
    m_title.setShadowCount(5);
    m_title.setString("     space \nscavengers");
    m_title.setBackgroundTexture(m_context->textures->getTexture("title-background"));
    m_title.setBackgroundEnabled(true);
    m_title.setCharacterSize(70);

}


void MainMenuState::setupButtons() {
    const auto window_size = m_context->window->getSize();

    // New Button
    m_new_game_button.setSize(m_new_game_size);
    m_new_game_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_new_game_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f - m_new_game_size.y / 2.0f);
    m_new_game_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_new_game_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_new_game_button.setOutlineThickness(5.0f);
    m_new_game_button.setText("New Game");
    m_new_game_button.setFont(m_context->fonts->getFont("space-age"));
    m_new_game_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_new_game_button.setTextSize(50);

    // Load Button
    m_load_game_button.setSize(m_load_game_size);
    m_load_game_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_load_game_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f + m_load_game_size.y * 1.5f);
    m_load_game_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_load_game_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_load_game_button.setOutlineThickness(5.0f);
    m_load_game_button.setText("Load Game");
    m_load_game_button.setFont(m_context->fonts->getFont("space-age"));
    m_load_game_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_load_game_button.setTextSize(40);
    m_load_game_button.setEnabled(SaveManager::getInstance().isSaveFiles()); // Enable button if there are save files

    // Quit Button
    m_quit_button.setSize(m_quit_button_size);
    m_quit_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_quit_button_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f + m_quit_button_size.y * 4.8f);
    m_quit_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_quit_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_quit_button.setOutlineThickness(5.0f);
    m_quit_button.setText("Quit Game");
    m_quit_button.setFont(m_context->fonts->getFont("space-age"));
    m_quit_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_quit_button.setTextSize(40);
}
