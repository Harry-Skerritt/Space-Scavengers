//
// Created by Harry Skerritt on 24/10/2025.
//

#include "FontManager.h"

#include <iostream>


bool FontManager::loadFont(const std::string &font_name,
                           const std::string &file_name,
                           const std::string &resource_location)
{
    auto font = std::make_unique<sf::Font>();
    const std::string font_path = resource_location + file_name;

    if (font_name.empty())
    {
        std::cout << "[FontManager] Font name cannot be empty" << std::endl;
        return false;
    }

    if (!font->loadFromFile(font_path))
    {
        std::cout << "[FontManager] Error loading font \"" << font_name << "\" from: " << font_path << std::endl;
        return false;
    }

    m_fonts[font_name] = std::move(font);
    std::cout << "[FontManager] Loaded font: \"" << font_name << "\"" << std::endl;
    return true;
}

sf::Font* FontManager::getFont(const std::string &font_name) const {
    if (font_name.empty()) {
        throw std::invalid_argument("[FontManager] Font name cannot be empty");
    }

    try {
        return m_fonts.at(font_name).get();
    } catch (const std::out_of_range &e) {
        std::cerr << "[FontManager] Font \"" << font_name << " \" does not exist. E: " << e.what() << std::endl;
        return nullptr;
    }

}



