//
// Created by Harry Skerritt on 13/03/2026.
//


#include "SaveManager.h"

SaveManager::SaveManager() {
    setSaveDirectory(m_save_dir);
}


void SaveManager::saveGame(const std::string &filename, SaveData &data) const {
    nlohmann::json save_data;

    std::cout << "[SaveManager] Saving game..." << std::endl;

    // World
    save_data["world"]["width"] = data.tile_map_x;
    save_data["world"]["height"] = data.tile_map_y;
    save_data["world"]["seed"] = data.world_seed;

    // Camera
    save_data["camera"]["mode"] = static_cast<int>(data.camera_mode);
    save_data["camera"]["zoom"] = data.camera_zoom;

    // Player
    save_data["player"]["x"] = data.player_x;
    save_data["player"]["y"] = data.player_y;

    // Items
    save_data["items"]["count"] = data.item_count;
    save_data["items"]["data"] = nlohmann::json::array(); // Todo: Actually add items


    std::string file_path = m_save_dir + filename;
    std::ofstream file(file_path);
    if (file.is_open()) {
        file << save_data.dump(4);
        file.flush();
        file.close();
        std::cout << "[SaveManager] Game Saved! Save Located at: " << file_path << std::endl;
    } else {
        std::cout << "[SaveManager] Failed to save game!" << std::endl;
    }
}

std::optional<SaveData> SaveManager::loadGame(const std::string &filename) const {
    const std::string file_path = m_save_dir + filename;
    std::ifstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "[SaveManager] Could not open: " << file_path << std::endl;
        return std::nullopt;
    }

    try {
        nlohmann::json j;
        file >> j;

        SaveData save_data;
        save_data.tile_map_x = j["world"]["width"].get<int>();
        save_data.tile_map_y = j["world"]["height"].get<int>();
        save_data.world_seed = j["world"]["seed"].get<long>();

        save_data.camera_mode = static_cast<CameraMode>(j["camera"]["mode"].get<int>());
        save_data.camera_zoom = j["camera"]["zoom"].get<float>();

        save_data.player_x = j["player"]["x"].get<int>();
        save_data.player_y = j["player"]["y"].get<int>();

        save_data.item_count = j["items"]["count"].get<int>();
        // Todo: Items

        return save_data;
    } catch (const nlohmann::json::exception &e) {
        std::cerr << "[SaveManager] JSON Error: " << e.what() << std::endl;
        return std::nullopt;
    }
}


void SaveManager::setSaveDirectory(const std::string& path) {
    try {

        std::filesystem::path save_path = std::filesystem::absolute(path);

        // Check if path exists and create if not
        if (!std::filesystem::exists(save_path)) {
            if (std::filesystem::create_directories(save_path)) {
                std::cout << "[SaveManager] Directory created successfully." << std::endl;
            }
        }

        std::filesystem::path clean_path = std::filesystem::canonical(save_path);

        // Check path is valid
        if (std::filesystem::is_directory(clean_path)) {
            m_save_dir = clean_path.string();

            // Makesure "/" is at the end
            if (!m_save_dir.empty() && m_save_dir.back() != '/' && m_save_dir.back() != '\\') {
                m_save_dir += "/";
            }
        } else {
            std::cerr << "[SaveManager] Error: Path exists but is not a directory!" << std::endl;
        }

    } catch (const  std::filesystem::filesystem_error& e) {
        std::cerr << "[SaveManager] Filesystem Error: " << e.what() << std::endl;
    }
}


std::string SaveManager::getSaveFileName(bool is_autosave) {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);

    std::tm bt{};
#if defined(_MSC_VER)
    localtime_s(&bt, &now_time);
#else
    localtime_r(&now_time, &bt);
#endif

    std::ostringstream oss;
    if (is_autosave) {
        oss << "auto";
    }

    oss << "save-"
        << std::put_time(&bt, "%d-%m-%y-%H%M%S")
        << ".json";

    return oss.str();
}




