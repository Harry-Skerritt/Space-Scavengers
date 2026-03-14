//
// Created by Harry on 09/03/2026.
//

#include "MainMenuState.h"

#include <iostream>

MainMenuState::MainMenuState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f) {
    if (!m_main_menu_shader.loadFromFile("../Data/Shaders/gradient.frag", sf::Shader::Fragment)) {
        std::cerr << "[MainMenuState] Failed to load fragment shader" << std::endl;
        return;
    }

    auto window_size = m_context->window->getSize();

    m_background.setSize(static_cast<sf::Vector2f>(window_size));
    m_main_menu_shader.setUniform("resolution", m_background.getSize());

    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);

}


void MainMenuState::update(float dt) {
    m_elapsed_time += dt;
}

void MainMenuState::render(sf::RenderWindow &window) {
    m_main_menu_shader.setUniform("time", m_elapsed_time);
    window.draw(m_background, &m_main_menu_shader);
    window.draw(m_background_shadow);
}

// --- Event Handler ---
void MainMenuState::handleResize(float width, float height) {
    m_background.setSize({width, height});
    m_background_shadow.setSize({width, height});
    m_main_menu_shader.setUniform("resolution", sf::Vector2f(width, height));
}

void MainMenuState::handleKey(sf::Keyboard::Key key, float dt) {

}

void MainMenuState::handleMouseButtons(const sf::Event &event) {

}

void MainMenuState::handleMouseMove(int x, int y) {

}

void MainMenuState::handleMouseScrolled(float delta) {

}
