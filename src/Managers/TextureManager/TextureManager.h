//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H
#pragma once

#include <map>
#include <string>
#include <iostream>
#include <memory>

#include <SFML/Graphics.hpp>

class TextureManager {
// Funcs
public:
    bool loadTexture(const std::string& texture_name, const std::string& file_name, const std::string& resource_location = "../Data/Images/");
    [[nodiscard]] sf::Texture* getTexture(const std::string& texture_name) const;

// Vars
private:
    std::map<std::string, std::unique_ptr<sf::Texture>> m_textures;
};



#endif //TEXTUREMANAGER_H
