//
// Created by Harry Skerritt on 15/03/2026.
//

#include "ShaderManager.h"

bool ShaderManager::loadShader(const std::string &shader_name,
                               const std::string &file_name,
                               const sf::Shader::Type shader_type,
                               const std::string &resource_location)
{
    auto shader = std::make_unique<sf::Shader>();
    const std::string shader_path = resource_location + file_name;

    if (shader_name.empty()) {
        std::cerr << "[ShaderManager] Shader name cannot be empty" << std::endl;
        return false;
    }

    if (!shader->loadFromFile(shader_path, shader_type)) {
        std::cerr << "[ShaderManager] Failed to load shader \"" << shader_name << " \" from: " << shader_path << std::endl;
        return false;
    }

    m_shaders[shader_name] = std::move(shader);
    std::cout << "[ShaderManager] Loaded Shader \"" << shader_name << "\"" << std::endl;
    return true;
}

sf::Shader *ShaderManager::getShader(const std::string &shader_name) const {
    if (shader_name.empty()) {
        throw std::runtime_error("[ShaderManager] Shader name cannot be empty");
    }

    try {
        return m_shaders.at(shader_name).get();
    } catch (const std::out_of_range &e) {
        std::cerr << "[ShaderManager] Shader \"" << shader_name << " \" does not exist. E: " << e.what() << std::endl;
        return nullptr;
    }
}
