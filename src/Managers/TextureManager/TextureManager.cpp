//
// Created by Harry Skerritt on 27/02/2026.
//

#include "TextureManager.h"

void TextureManager::loadTexture(const std::string &name,  const std::string &file_name,const std::string &resource_location) {
    auto texture = std::make_unique<sf::Texture>();
    std::string texture_path = resource_location + name;

    if (texture->loadFromFile(texture_path)) {
        m_textures[name] = std::move(texture);
        std::cout << "[TextureManager] Loaded Texture \"" << name << "\"" << std::endl;
    } else {
        std::cerr << "[TextureManager] Failed to load texture \"" << name << " \" from: " << texture_path << std::endl;
    }
}

sf::Texture* TextureManager::getTexture(const std::string &name) const {
    try {
        return m_textures.at(name).get();
    } catch (const std::out_of_range &e) {
        std::cerr << "[TextureManager] Texture \"" << name << " \" does not exist. E: " << e.what() << std::endl;
        return nullptr;
    }
}


