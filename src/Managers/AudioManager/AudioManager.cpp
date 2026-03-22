//
// Created by Harry Skerritt on 22/03/2026.
//

#include "AudioManager.h"

#include <iostream>


// SFX
bool AudioManager::loadSound(const std::string &sound_name,
                             const std::string &file_name,
                             const std::string &resource_location)
{
    auto sound = std::make_unique<sf::SoundBuffer>();
    const std::string sound_path = resource_location + file_name;

    if (sound_name.empty()) {
        std::cerr << "[AudioManager] Sound name cannot be empty" << std::endl;
        return false;
    }

    if (!sound->loadFromFile(sound_path)) {
        std::cerr << "[AudioManager] Error loading sound \"" << sound_name << "\" from: " << sound_path << std::endl;
        return false;
    }

    m_sounds[sound_name] = std::move(sound);
    std::cout << "[AudioManager] Loaded sound: \"" << sound_name << "\"" << std::endl;
    return true;
}

void AudioManager::playSound(const std::string &sound_name) {
    // Remove finished sounds
    m_active_sounds.remove_if([](const sf::Sound& s) {
        return s.getStatus() == sf::Sound::Stopped;
    });


    if (sound_name.empty()) {
        throw std::invalid_argument("[AudioManager] Sound name cannot be empty");
    }

    try {
        auto& sound_buff = *m_sounds.at(sound_name);
        m_active_sounds.emplace_back(sound_buff);
        m_active_sounds.back().play();
    } catch (const std::out_of_range &e) {
        std::cerr << "[AudioManager] Sound \"" << sound_name << " \" does not exist. E: " << e.what() << std::endl;
    }
}


// Music
bool AudioManager::loadMusic(const std::string &music_name,
                             const std::string &file_name,
                             const std::string &resource_location)
{
    auto music = std::make_unique<sf::Music>();
    const std::string music_path = resource_location + file_name;

    if (music_name.empty()) {
        std::cerr << "[AudioManager] Music name cannot be empty" << std::endl;
        return false;
    }

    if (!music->openFromFile(music_path)) {
       std::cerr << "[AudioManager] Error loading music \"" << music_name << "\" from: " << music_path << std::endl;
        return false;
    }

    m_music[music_name] = std::move(music);
    std::cout << "[AudioManager] Loaded music: \"" << music_name << "\"" << std::endl;
    return true;
}

void AudioManager::playMusic(const std::string &music_name, bool loop) {
    if (music_name.empty()) {
        throw std::invalid_argument("[AudioManager] Music name cannot be empty");
    }

    try {
        auto music = m_music.at(music_name).get();
        music->setLoop(loop);
        music->play();
    } catch (const std::out_of_range &e) {
        std::cerr << "[AudioManager] Music \"" << music_name << " \" does not exist. E: " << e.what() << std::endl;
    }
}

void AudioManager::stopMusic(const std::string &music_name) {
    if (music_name.empty()) {
        throw std::invalid_argument("[AudioManager] Music name cannot be empty");
    }

    try {
        auto music = m_music.at(music_name).get();
        music->stop();
    } catch (const std::out_of_range &e) {
        std::cerr << "[AudioManager] Music \"" << music_name << " \" does not exist. E: " << e.what() << std::endl;
    }
}
