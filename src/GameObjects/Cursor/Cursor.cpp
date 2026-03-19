//
// Created by Harry Skerritt on 13/03/2026.
//

#include "Cursor.h"

#include "../../Managers/TextureManager/TextureManager.h"
#include "../../Managers/SharedContext.h"

Cursor::Cursor(SharedContext *context) : GameObject(context)
{
    m_context->cursor_state = CursorState::POINT;
    last_cursor_state = {};

    cursor_registry[CursorState::POINT] = { "cursor-point", { 10.f, 10.f } };
    cursor_registry[CursorState::NOT_ALLOWED] = { "cursor-not-allowed", { 32.0f, 32.0f } };
    cursor_registry[CursorState::PICKAXE] = { "cursor-pickaxe", { 18.0f, 18.0f } };
    cursor_registry[CursorState::GRAB] = { "cursor-grab",{ 24.0f, 10.f } };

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
    auto [texture_name, offset] = cursor_registry.find(m_context->cursor_state)->second;
    const auto texture = m_context->textures->getTexture(texture_name);
    m_sprite.setTexture(*texture);

    // Origin
    m_sprite.setOrigin(offset.x, offset.y);

    // Scale
    const float scale_x = cursor_size / static_cast<float>(texture->getSize().x);
    const float scale_y = cursor_size / static_cast<float>(texture->getSize().y);
    m_sprite.setScale(scale_x, scale_y);
}





