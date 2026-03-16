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

    // Allow the correct cursor state whilst in menu
    m_incoming_cursor = m_context->cursor_state;
    m_context->cursor_state = CursorState::Point;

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

    window.draw(m_left_banner);
    window.draw(m_right_banner);
    window.draw(m_title);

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
        exitState();
    }
}

void PauseMenuState::handleMouseButtons(const sf::Event &event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            if (m_resume_button.isHovered()) {
                // Resume Game
                exitState();
            }
            else if (m_save_button.isHovered()) {
                // Save Game
                m_context->save_requested = true;
                exitState();
            }
            else if (m_menu_button.isHovered()) {
                // Save and Quit
                m_context->save_and_quit_requested = true;
                exitState();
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
    m_title.setSize({ 560, 130 });
    m_title.setPosition(
        m_context->window->getSize().x / 2.0f - m_title.getGlobalBounds().width / 2.0f,
        m_title.getGlobalBounds().height * 0.65f
    );

    m_title.setFont(m_context->fonts->getFont("dream-mma"));
    m_title.setCharacterSize(40);
    m_title.setMainColour(UIPalette::title_main_colour);
    m_title.setShadowColour(UIPalette::title_shadow_colour);
    m_title.setShadowEnabled(true);
    m_title.setShadowCount(5);
    m_title.setString("paused");
    m_title.setBackgroundTexture(m_context->textures->getTexture("title-background"));
    m_title.setBackgroundEnabled(true);
    m_title.setCharacterSize(90);

    float window_width = static_cast<float>(m_context->window->getSize().x);
    float banner_height = 50.0f;

    float slant_offset = banner_height * 2.0f;

    float centre_gap = 150.0f;
    float dynamic_width = (window_width / 2.0f) - centre_gap;

    m_left_banner.setPointCount(4);
    m_left_banner.setPoint(0, {0.0f, 0.0f});
    m_left_banner.setPoint(1, {dynamic_width - slant_offset, 0.0f});
    m_left_banner.setPoint(2, {dynamic_width, banner_height});
    m_left_banner.setPoint(3, {0.0f, banner_height});
    m_left_banner.setPosition(0, 125);

    m_left_banner.setFillColor(UIPalette::pause_banner_colour);

    m_right_banner.setPointCount(4);
    m_right_banner.setPoint(0, {0.0f, 0.0f});
    m_right_banner.setPoint(1, {dynamic_width, 0.0f});
    m_right_banner.setPoint(2, {dynamic_width, banner_height});
    m_right_banner.setPoint(3, {slant_offset, banner_height});
    m_right_banner.setPosition(window_width - dynamic_width, 125);

    m_right_banner.setFillColor(UIPalette::pause_banner_colour);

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

void PauseMenuState::exitState() {
    m_context->cursor_state = m_incoming_cursor;
    m_context->state_manager->popState();
}


