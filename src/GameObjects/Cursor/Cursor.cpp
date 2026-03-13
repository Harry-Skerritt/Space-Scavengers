//
// Created by Harry Skerritt on 13/03/2026.
//

#include "Cursor.h"

#include "../../Managers/TextureManager/TextureManager.h"
#include "../../Managers/SharedContext.h"

Cursor::Cursor(SharedContext *context) : GameObject(context)
{
    m_context->cursor_state = CursorState::Point;

    cursor_registry[CursorState::Point] = "cursor-point";
    cursor_registry[CursorState::NotAllowed] = "cursor-not-allowed";
}

void Cursor::init() {
    updateCursorTexture();
}

void Cursor::update(float dt) {
    const sf::Vector2i mouse_pos = sf::Mouse::getPosition(*m_context->window);
    const sf::Vector2f world_pos = m_context->window->mapPixelToCoords(mouse_pos);
    m_sprite.setPosition(world_pos);

    if (m_context->cursor_state != last_cursor_state) {
        updateCursorTexture();
        last_cursor_state = m_context->cursor_state;
    }
}

void Cursor::draw(sf::RenderTarget &target, const sf::RenderStates states) const {
    GameObject::draw(target, states);
}


void Cursor::setCursorState(const CursorState state) {
    m_context->cursor_state = state;
    updateCursorTexture();
}


// --- Private ---
void Cursor::updateCursorTexture() {
    // Texture
    const std::string texture_name = cursor_registry.find(m_context->cursor_state)->second;
    auto texture = m_context->textures->getTexture(texture_name);
    m_sprite.setTexture(*texture);

    // Origin
    m_sprite.setOrigin(0.0f, 0.0f);

    // Scale
    const float scale_x = cursor_size / static_cast<float>(texture->getSize().x);
    const float scale_y = cursor_size / static_cast<float>(texture->getSize().y);
    m_sprite.setScale(scale_x, scale_y);
}





