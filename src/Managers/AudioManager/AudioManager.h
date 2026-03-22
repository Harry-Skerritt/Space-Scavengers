//
// Created by Harry Skerritt on 22/03/2026.
//

#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <map>
#include <string>
#include <memory>
#include <list>
#include <SFML/Audio.hpp>

class AudioManager {
// Funcs
public:
    bool loadSound(const std::string& sound_name, const std::string& file_name, const std::string& resource_location = "../Data/Audio/SFX/");
    void playSound(const std::string& sound_name);
    void setSoundVolume(float volume);

    bool loadMusic(const std::string& music_name, const std::string& file_name, const std::string& resource_location = "../Data/Audio/Music/");
    void playMusic(const std::string& music_name, bool loop = false);
    void stopMusic();
    void setMusicVolume(float volume);

// Vars
private:
    std::map<std::string, std::unique_ptr<sf::SoundBuffer>> m_sounds;
    std::list<sf::Sound> m_active_sounds;

    std::map<std::string, std::unique_ptr<sf::Music>> m_music;
    sf::Music* m_active_music = nullptr;

    float m_sound_volume = 0.0f;
    float m_music_volume = 0.0f;
};



#endif //AUDIOMANAGER_H
