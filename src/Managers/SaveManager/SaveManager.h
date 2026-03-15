//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H

#include <vector>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <fstream>
#include <iostream>

#include <nlohmann/json.hpp>

#include "../../GameObjects/GameObject.h"
#include "../../World/Camera.h"

struct SaveData {
    // World
    int tile_map_x;
    int tile_map_y;
    long world_seed;

    // Camera
    CameraMode camera_mode;
    float camera_zoom;

    // Player
    int player_x;
    int player_y;

    // Items
    int item_count;
    std::vector<GameObject> items;
};

class SaveManager {
// Funcs
public:
    SaveManager(const SaveManager&) = delete;
    SaveManager& operator=(const SaveManager&) = delete;

    static SaveManager& getInstance() {
        static SaveManager instance;
        return instance;
    }

    void saveGame(const std::string& filename, SaveData& data) const;
    std::optional<SaveData> loadGame(const std::string& filename) const;

    bool setSaveDirectory(const std::string& path);
    bool isSaveFiles();

    std::string getSaveFileName(bool is_autosave = false);


// Vars
private:
    SaveManager();
    std::string m_save_dir = "../Data/Saves/";
};



#endif //SAVEMANAGER_H
