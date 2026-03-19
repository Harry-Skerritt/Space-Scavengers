//
// Created by Harry Skerritt on 24/10/2025.
//

#ifndef FONTMANAGER_H
#define FONTMANAGER_H
#pragma once

#include <map>
#include <memory>

#include <SFML/Graphics.hpp>


class FontManager {
// Funcs
public:
    bool loadFont(const std::string& font_name, const std::string& file_name, const std::string& resource_location = "../Data/Fonts/");
    sf::Font* getFont(const std::string& name) const;

// Vars
public:

private:
    std::map<std::string, std::unique_ptr<sf::Font>> m_fonts;

};



#endif //FONTMANAGER_H
