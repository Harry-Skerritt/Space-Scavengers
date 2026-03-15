//
// Created by Harry Skerritt on 15/03/2026.
//

#include "LoadGameState.h"

#include "../UIColourPalette.h"
#include "../../Tools.h"
#include "../../Managers/TextureManager/TextureManager.h"
#include "../MainMenuState/MainMenuState.h"


LoadGameState::LoadGameState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f)
{

    m_main_menu_shader = m_context->shaders->getShader("main-menu-shader");

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::Static);

    const auto window_size = m_context->window->getSize();
    LoadGameState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));

    setupBackgrounds();
    setupTitle();
    setupButtons();
}

void LoadGameState::update(float dt) {
    m_elapsed_time += dt;

    m_back_button.handleHover(*m_context->window, m_camera.getCameraView());
}

void LoadGameState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());
    m_main_menu_shader->setUniform("time", m_elapsed_time);
    window.draw(m_background, m_main_menu_shader);
    window.draw(m_background_shadow);

    window.draw(m_title);

    window.draw(m_back_button);

}


// --- Event Handlers ---
void LoadGameState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);

    setupBackgrounds();
    setupTitle();
    setupButtons();
}

void LoadGameState::handleKey(sf::Keyboard::Key key, float dt) {}

void LoadGameState::handleMouseButtons(const sf::Event &event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            if (m_back_button.isHovered()) {
                // Go Back
                m_context->state_manager->popState();
            }
        }
    }
}

void LoadGameState::handleMouseMove(int x, int y) {

}

void LoadGameState::handleMouseScrolled(float delta) {

}

// --- PRIVATE ---
void LoadGameState::setupBackgrounds() {
    auto window_size = m_context->window->getSize();

    // Shader Background
    m_background.setSize(static_cast<sf::Vector2f>(window_size));
    m_main_menu_shader->setUniform("resolution", m_background.getSize());

    // Background Dark
    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);
}

void LoadGameState::setupTitle() {
    m_title.setTexture(*m_context->textures->getTexture("load-title"));
    m_title.setPosition(
        m_context->window->getSize().x / 2.0f - m_title.getGlobalBounds().width / 2.0f,
        -m_title.getGlobalBounds().height / 5.0f
    );
}

void LoadGameState::setupButtons() {
    m_back_button.setSize(m_back_button_size);
    m_back_button.setPosition(Tools::getPositionScaling(*m_context->window, {60, 628}));
    m_back_button.setOutlineColour(UIPalette::button_color, UIPalette::button_hovered_colour);
    m_back_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_back_button.setOutlineThickness(5.0f);
    m_back_button.setText("< Back");
    m_back_button.setFont(m_context->fonts->getFont("space-age"));
    m_back_button.setTextColour(UIPalette::button_color, UIPalette::button_hovered_colour);
    m_back_button.setTextSize(40);
}





