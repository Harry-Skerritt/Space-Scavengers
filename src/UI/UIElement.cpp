//
// Created by Harry Skerritt on 14/03/2026.
//

#include "UIElement.h"

void UIElement::handleEvents(const sf::Event &event) {

}

bool UIElement::isMouseOver(const sf::Vector2f mouse_pos) const {
    return getGlobalBounds().contains(mouse_pos);
}
