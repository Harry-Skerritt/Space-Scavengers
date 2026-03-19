//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef SHADERMANAGER_H
#define SHADERMANAGER_H
#pragma once

#include <map>
#include <string>
#include <iostream>
#include <memory>

#include <SFML/Graphics.hpp>

class ShaderManager {
// Funcs
public:
    bool loadShader(const std::string& shader_name, const std::string& file_name, sf::Shader::Type shader_type, const std::string& resource_location = "../Data/Shaders/");
    [[nodiscard]] sf::Shader* getShader(const std::string& shader_name) const;

// Vars
private:
    std::map<std::string, std::unique_ptr<sf::Shader>> m_shaders;

};



#endif //SHADERMANAGER_H
