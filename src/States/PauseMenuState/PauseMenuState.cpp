//
// Created by Harry Skerritt on 15/03/2026.
//

#include "PauseMenuState.h"

#include "../UIColourPalette.h"
#include "../../Managers/TextureManager/TextureManager.h"

PauseMenuState::PauseMenuState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f)
{
    m_pause_shader = m_context->shaders->getShader("pause-shader");

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::Static);

    const auto window_size = m_context->window->getSize();
    PauseMenuState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));


    // Position Elements
    setupBackgrounds();
    setupTitle();
    setupButtons();
}

void PauseMenuState::update(float dt) {
    m_elapsed_time += dt;

    m_resume_button.handleHover(*m_context->window, m_camera.getCameraView());
    m_save_button.handleHover(*m_context->window, m_camera.getCameraView());
    m_menu_button.handleHover(*m_context->window, m_camera.getCameraView());
}

void PauseMenuState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());
    m_pause_shader->setUniform("time", m_elapsed_time);
    window.draw(m_background, m_pause_shader);
    window.draw(m_background_shadow);

    window.draw(m_title_sprite);

    window.draw(m_resume_button);
    window.draw(m_save_button);
    window.draw(m_menu_button);
}

// --- Event Handlers ---
void PauseMenuState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);

    setupBackgrounds();
    setupTitle();
    setupButtons();
}


void PauseMenuState::handleKey(sf::Keyboard::Key key, float dt) {
    if (key == sf::Keyboard::Escape) {
        m_context->state_manager->popState();
    }
}

void PauseMenuState::handleMouseButtons(const sf::Event &event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            if (m_resume_button.isHovered()) {
                // Resume Game
                m_context->state_manager->popState();
            } else if (m_save_button.isHovered()) {
                // Save Game
                // Todo: Add flag to context to save
                m_context->state_manager->popState();
            } else if (m_menu_button.isHovered()) {
                // Todo: Make it save and then go to menu
            }
        }
    }
}

void PauseMenuState::handleMouseMove(int x, int y) {

}

void PauseMenuState::handleMouseScrolled(float delta) {

}

// --- PRIVATE ---
void PauseMenuState::setupBackgrounds() {
    auto window_size = m_context->window->getSize();

    // Shader Background
    m_background.setSize(static_cast<sf::Vector2f>(window_size));
    m_pause_shader->setUniform("resolution", m_background.getSize());

    // Background Dark
    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);
}

void PauseMenuState::setupTitle() {
    m_title_sprite.setTexture(*m_context->textures->getTexture("pause-title"));
    m_title_sprite.setPosition(
      m_context->window->getSize().x / 2.0f - m_title_sprite.getGlobalBounds().width / 2.0f,
      -m_title_sprite.getGlobalBounds().height / 5.0f
  );
}

void PauseMenuState::setupButtons() {
    const auto window_size = m_context->window->getSize();

    // Resume Button
    m_resume_button.setSize(m_button_size);
    m_resume_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_button_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f - m_button_size.y / 2.0f);
    m_resume_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_resume_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_resume_button.setOutlineThickness(5.0f);
    m_resume_button.setText("Resume");
    m_resume_button.setFont(m_context->fonts->getFont("space-age"));
    m_resume_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_resume_button.setTextSize(50);

    // Save Button
    m_save_button.setSize(m_button_size);
    m_save_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_button_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f + m_button_size.y * 1.5f);
    m_save_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_save_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_save_button.setOutlineThickness(5.0f);
    m_save_button.setText("Save");
    m_save_button.setFont(m_context->fonts->getFont("space-age"));
    m_save_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_save_button.setTextSize(40);

    // Quit Button
    m_menu_button.setSize(m_button_size);
    m_menu_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_button_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f + m_button_size.y * 3.5f);
    m_menu_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_menu_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_menu_button.setOutlineThickness(5.0f);
    m_menu_button.setText("Menu");
    m_menu_button.setFont(m_context->fonts->getFont("space-age"));
    m_menu_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_menu_button.setTextSize(40);
}


