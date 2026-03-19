//
// Created by Harry Skerritt on 30/11/2025.
//

#ifndef FEEDBACKFADE_H
#define FEEDBACKFADE_H
#pragma once

#include <SFML/Graphics.hpp>
#include <string>

#include "../Base/UIElement.h"

// Taken from Critters Crossing
// https://github.com/Harry-Skerritt/mgicpp-critter-crossing/blob/main/src/Effects/FeedbackFade/FeedbackFade.h

enum class FadeState { FADE_IN, FADE_OUT, HOLD, NONE };

class VignetteFade : public UIElement {
// Funcs
public:
  VignetteFade(float fade_in = 1.0f, float fade_out = 1.0f, float hold = 0.2f);

  void update(float dt) override;

  void startFeedback();
  bool isFeedbackFinished() const { return m_feedback_finished; }

  void setFadeTimes(float fade_in, float fade_out, float hold);

  void setTexture(sf::Texture* texture);

  sf::FloatRect getGlobalBounds() const override;

protected:
  void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

private:
  void fade(float t);

// Vars
public:
private:
  sf::Texture* m_feedback_texture = nullptr;
  sf::Sprite m_feedback_sprite;

  FadeState m_fade_state = FadeState::NONE;

  float m_fade_in_time;
  float m_fade_out_time;
  float m_hold_time;
  float m_timer = 0.0f;

  sf::Color m_fade_colour = sf::Color::White;

  bool m_feedback_finished = false;

};



#endif //FEEDBACKFADE_H
