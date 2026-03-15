//
// Created by Harry Skerritt on 15/03/2026.
//

#include "LoadGameState.h"


LoadGameState::LoadGameState(SharedContext *context)
    : m_context(context)
{

    m_camera.setCameraMaxZoom(1.0f);
    m_camera.setCameraMinZoom(1.0f);
    m_camera.setCameraMode(CameraMode::Static);

    const auto window_size = m_context->window->getSize();
    LoadGameState::handleResize(static_cast<float>(window_size.x), static_cast<float>(window_size.y));

}

void LoadGameState::update(float dt) {

}

void LoadGameState::render(sf::RenderWindow &window) {
    window.setView(*m_camera.getCameraView());

}


// --- Event Handlers ---
void LoadGameState::handleResize(float width, float height) {
    m_camera.setNewCameraView(width, height, width / 2.0, height / 2.0);
    m_camera.setCameraZoom(1.0f);


}

void LoadGameState::handleKey(sf::Keyboard::Key key, float dt) {}

void LoadGameState::handleMouseButtons(const sf::Event &event) {

}

void LoadGameState::handleMouseMove(int x, int y) {

}

void LoadGameState::handleMouseScrolled(float delta) {

}




