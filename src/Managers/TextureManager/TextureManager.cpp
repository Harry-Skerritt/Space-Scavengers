//
// Created by Harry Skerritt on 27/02/2026.
//

#include "TextureManager.h"

bool TextureManager::loadTexture(const std::string &texture_name,
                                 const std::string &file_name,
                                 const std::string &resource_location)
{
    auto texture = std::make_unique<sf::Texture>();
    const std::string texture_path = resource_location + file_name;

    if (texture_name.empty()) {
        std::cerr << "[TextureManager] Texture name cannot be empty" << std::endl;
        return false;
    }

    if (!texture->loadFromFile(texture_path)) {
        std::cerr << "[TextureManager] Failed to load texture \"" << texture_name << " \" from: " << texture_path << std::endl;
        return false;
    }

    m_textures[texture_name] = std::move(texture);
    std::cout << "[TextureManager] Loaded Texture \"" << texture_name << "\"" << std::endl;
    return true;
}

sf::Texture* TextureManager::getTexture(const std::string &texture_name) const {
    if (texture_name.empty()) {
        throw std::invalid_argument("[TextureManager] Texture name cannot be empty");
    }

    try {
        return m_textures.at(texture_name).get();
    } catch (const std::out_of_range &e) {
        std::cerr << "[TextureManager] Texture \"" << texture_name << " \" does not exist. E: " << e.what() << std::endl;
        return nullptr;
    }
}


