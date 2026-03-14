//
// Created by Harry on 09/03/2026.
//

#include "MainMenuState.h"

#include <iostream>

#include "../GameState/GameState.h"

MainMenuState::MainMenuState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f) {
    if (!m_main_menu_shader.loadFromFile("../Data/Shaders/gradient.frag", sf::Shader::Fragment)) {
        std::cerr << "[MainMenuState] Failed to load fragment shader" << std::endl;
        return;
    }

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::Static);

    const auto window_size = m_context->window->getSize();
    MainMenuState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));


    // Position Elements
    setupBackgrounds();
    setupButtons();

}


void MainMenuState::update(float dt) {
    m_elapsed_time += dt;

    m_play_button.update(dt, *m_context->window);
    m_load_button.update(dt, *m_context->window);
}

void MainMenuState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());
    m_main_menu_shader.setUniform("time", m_elapsed_time);
    window.draw(m_background, &m_main_menu_shader);
    window.draw(m_background_shadow);

    window.draw(m_play_button);
    window.draw(m_load_button);
}

// --- Event Handler ---
void MainMenuState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);
    setupBackgrounds();
    setupButtons();
}


void MainMenuState::handleKey(sf::Keyboard::Key key, float dt) {
    if (key == sf::Keyboard::P) {
        m_context->state_manager->pushState(std::make_unique<GameState>(m_context));
    }
}

void MainMenuState::handleMouseButtons(const sf::Event &event) {
    m_play_button.handleEvents(event);
    m_load_button.handleEvents(event);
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
    m_main_menu_shader.setUniform("resolution", m_background.getSize());

    // Background Dark
    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);
}

void MainMenuState::setupButtons() {
    const auto window_size = m_context->window->getSize();

    // Play Button
    m_play_button.setSize(m_play_button_size);
    m_play_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_play_button_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f - m_play_button_size.y / 2.0f);
    m_play_button.setOutlineColour(m_button_color, m_button_hovered_colour);
    m_play_button.setFillColour(m_button_background, m_button_background_hovered);
    m_play_button.setOutlineThickness(5.0f);
    m_play_button.setText("Play");
    m_play_button.setFont(m_context->fonts->getFont("space-age"));
    m_play_button.setTextColour(m_button_color, m_button_hovered_colour);
    m_play_button.setTextSize(50);

    // Load Button
    m_load_button.setSize(m_play_button_size);
    m_load_button.setPosition(
        static_cast<float>(window_size.x) / 2.0f - m_play_button_size.x / 2.0f,
        static_cast<float>(window_size.y) / 2.0f - m_play_button_size.y / 2.0f);
    m_load_button.setOutlineColour(m_button_color, m_button_hovered_colour);
    m_load_button.setFillColour(m_button_background, m_button_background_hovered);
    m_load_button.setOutlineThickness(5.0f);
    m_load_button.setText("Play");
    m_load_button.setFont(m_context->fonts->getFont("space-age"));
    m_load_button.setTextColour(m_button_color, m_button_hovered_colour);
    m_load_button.setTextSize(50);
}
