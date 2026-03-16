//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef UICOLOURPALETTE_H
#define UICOLOURPALETTE_H

#include <SFML/Graphics.hpp>

namespace UIPalette {
    inline sf::Color button_background = sf::Color(0, 0, 0, 100);
    inline sf::Color button_background_hovered = sf::Color(0, 0, 0, 50);

    inline sf::Color button_colour = sf::Color(0, 187, 255, 255);
    inline sf::Color button_hovered_colour = sf::Color(153, 228, 255, 255);

    inline sf::Color play_button_colour = sf::Color(0, 238, 255);
    inline sf::Color play_button_hovered_colour = sf::Color(123, 0, 195);

    inline sf::Color title_main_colour = sf::Color(0, 238, 255);
    inline sf::Color title_shadow_colour = sf::Color(123, 0, 195);

    inline sf::Color pause_banner_colour = sf::Color(5, 147, 157, 255);

}

#endif //UICOLOURPALETTE_H
