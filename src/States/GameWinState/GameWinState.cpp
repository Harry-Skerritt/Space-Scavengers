//
// Created by Harry Skerritt on 22/03/2026.
//

#include "GameWinState.h"
#include "../../Tools.h"
#include "../../Managers/TextureManager/TextureManager.h"
#include "../../UI/UIColourPalette.h"


GameWinState::GameWinState(SharedContext *context)
    : m_context(context), m_elapsed_time(0.0f)
{
    m_star_shader = m_context->shaders->getShader("star-shader");

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::STATIC);

    const auto window_size = m_context->window->getSize();
    GameWinState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));

    setupBackgrounds();
    setupTitle();
    setupImage();
    setupButtons();
}

void GameWinState::update(float dt) {
    m_elapsed_time += dt;
    m_menu_button.handleHover(*m_context->window, m_camera.getCameraView());
}

void GameWinState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());

    m_star_shader->setUniform("time", m_elapsed_time);
    window.draw(m_background, m_star_shader);
    window.draw(m_background_shadow);

    window.draw(m_title);
    window.draw(m_message);

    window.draw(m_player_image);

    window.draw(m_menu_button);
}

// --- Event Handlers ---
void GameWinState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0f, height / 2.0f);
    m_camera.setCameraZoom(1.0f);

    setupBackgrounds();
    setupTitle();
    setupImage();
    setupButtons();
}

void GameWinState::handleKey(sf::Keyboard::Key key, float dt) {}


void GameWinState::handleMouseButtons(const sf::Event &event) {
    if (!m_context || !m_context->window) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
             if (m_menu_button.isHovered()) {
                // Save and Quit to menu
                m_context->save_and_quit_requested = true;
                m_context->state_manager->popState();
            }
        }
    }
}

void GameWinState::handleMouseMove(int x, int y) {}

void GameWinState::handleMouseScrolled(float delta) {}

// --- PRIVATE ---
void GameWinState::setupBackgrounds() {
    auto window_size = m_context->window->getSize();

    // Shader Background
    m_background.setSize(static_cast<sf::Vector2f>(window_size));
    m_star_shader->setUniform("resolution", m_background.getSize());

    // Background Dark
    m_background_shadow.setSize(static_cast<sf::Vector2f>(window_size));
    m_background_shadow.setFillColor(m_background_color);
}

void GameWinState::setupTitle() {
    m_title.setSize({ 580, 110 });
    m_title.setFont(m_context->fonts->getFont("dream-mma"));
    m_title.setMainColour(UIPalette::title_main_colour);
    m_title.setShadowColour(UIPalette::title_shadow_colour);
    m_title.setShadowEnabled(true);
    m_title.setShadowCount(5);
    m_title.setString("you win");
    m_title.setBackgroundTexture(m_context->textures->getTexture("title-background"));
    m_title.setBackgroundEnabled(true);
    m_title.setCharacterSize(90);
    m_title.setPosition(
       m_context->window->getSize().x / 2.0f - m_title.getGlobalBounds().width / 2.0f,
       m_title.getGlobalBounds().height * 0.35f
    );

    m_message.setFont(*m_context->fonts->getFont("space-age"));
    m_message.setFillColor(sf::Color::White);
    m_message.setString("You escaped the moon!");
    m_message.setCharacterSize(40);

    auto msg_bounds = m_message.getGlobalBounds();
    m_message.setPosition(
        m_context->window->getSize().x / 2.0f - msg_bounds.width / 2.0f,
        Tools::getPositionScaling(*m_context->window, { 0.0f, 167.0f }).y
    );
}

void GameWinState::setupImage() {
    m_player_image.setTexture(*m_context->textures->getTexture("player-win"));

    auto img_bounds = m_player_image.getGlobalBounds();
    m_player_image.setPosition(
        m_context->window->getSize().x / 2.0f - img_bounds.width / 2.0f,
        m_context->window->getSize().y / 2.0f - img_bounds.height / 2.0f
    );
}

void GameWinState::setupButtons() {
    // Quit Button
    m_menu_button.setSize(m_button_size);
    m_menu_button.setPosition(Tools::getPositionScaling(*m_context->window, { 463.0f, 570.0f }));
    m_menu_button.setOutlineColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_menu_button.setFillColour(UIPalette::button_background, UIPalette::button_background_hovered);
    m_menu_button.setOutlineThickness(5.0f);
    m_menu_button.setText("Menu");
    m_menu_button.setFont(m_context->fonts->getFont("space-age"));
    m_menu_button.setTextColour(UIPalette::button_colour, UIPalette::button_hovered_colour);
    m_menu_button.setTextSize(40);
}