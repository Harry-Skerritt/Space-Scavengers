//
// Created by Harry Skerritt on 30/11/2025.
//

#include "VignetteFade.h"

#include <iostream>

VignetteFade::VignetteFade(const float fade_in, const float fade_out, const float hold) {
  m_fade_in_time = fade_in;
  m_fade_out_time = fade_out;
  m_hold_time = hold;
}


void VignetteFade::update(float dt)
{
    m_timer += dt;
    switch (m_fade_state)
    {
      case FadeState::NONE:
        break;

      case FadeState::FADE_IN:
        m_feedback_finished = false;
        if (m_timer >= m_fade_in_time)
        {
          m_feedback_sprite.setColor(m_fade_colour);
          m_timer = 0.0f;
          m_fade_state = FadeState::HOLD;
        }
        else
        {
            float t = m_timer / m_fade_in_time;
            fade(t);
        }
        break;

      case FadeState::HOLD:
        if (m_timer >= m_hold_time)
        {
          m_timer = 0.0f;
          m_fade_state = FadeState::FADE_OUT;
        }
        break;

    case FadeState::FADE_OUT:
        if (m_timer >= m_fade_out_time)
        {
          sf::Color final = m_fade_colour;
          final.a = 0;
          m_feedback_sprite.setColor(final);

          m_timer = 0.0f;
          m_fade_state = FadeState::NONE;
          m_feedback_finished = true;
        }
        else
        {
          float t = 1.0f - (m_timer / m_fade_out_time);
          fade(t);
        }
        break;
    }
}

void VignetteFade::draw(sf::RenderTarget &target, sf::RenderStates states) const {
  states.transform *= getTransform();
  target.draw(m_feedback_sprite, states);
}

void VignetteFade::startFeedback() {
  m_fade_state = FadeState::FADE_IN;
  m_timer = 0.0f;

  sf::Color col = m_fade_colour;
  col.a = 0;
  m_feedback_sprite.setColor(col);
}

void VignetteFade::setFadeTimes(const float fade_in, const float fade_out, const float hold) {
  m_fade_in_time = fade_in;
  m_fade_out_time = fade_out;
  m_hold_time = hold;
}


void VignetteFade::setTexture(sf::Texture *texture) {
  m_feedback_texture = texture;
  m_feedback_sprite.setTexture(*m_feedback_texture);

  sf::Color col = m_fade_colour;
  col.a = 0;
  m_feedback_sprite.setColor(col);
}

sf::FloatRect VignetteFade::getGlobalBounds() const {
  return m_feedback_sprite.getGlobalBounds();
}



// --- PRIVATE ---
void VignetteFade::fade(const float t) {
  sf::Color colour = m_fade_colour;
  colour.a = static_cast<sf::Uint8>(255 * t);
  m_feedback_sprite.setColor(colour);
}

