//
// Created by Harry Skerritt on 13/03/2026.
//


#include "SaveManager.h"

SaveManager::SaveManager() {
    setSaveDirectory(m_save_dir);
}


std::string SaveManager::saveGame(const std::string &filename, SaveData &data) const {
    nlohmann::json save_data;

    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&now_time), "%d-%m-%Y");
    std::string current_time_str = ss.str();

    std::cout << "[SaveManager] Saving game..." << std::endl;

    // Dates
    if (data.creation_date.empty()) {
        data.creation_date = current_time_str;
    }

    data.last_played_date = current_time_str;

    save_data["metadata"]["created"] = data.creation_date;
    save_data["metadata"]["last_played"] = data.last_played_date;

    // World
    save_data["world"]["width"] = data.tile_map_x;
    save_data["world"]["height"] = data.tile_map_y;
    save_data["world"]["seed"] = data.world_seed;
    save_data["world"]["debug"] = data.debug_mode;

    // Camera
    save_data["camera"]["mode"] = static_cast<int>(data.camera_mode);
    save_data["camera"]["zoom"] = data.camera_zoom;

    // Player
    save_data["player"]["x"] = data.player_x;
    save_data["player"]["y"] = data.player_y;
    save_data["player"]["spawn_x"] = data.player_spawn_x;
    save_data["player"]["spawn_y"] = data.player_spawn_y;
    save_data["player"]["health"] = data.player_health;
    save_data["player"]["oxygen"] = data.player_oxygen;
    save_data["player"]["alive"] = data.player_alive;
    save_data["player"]["ammo"] = data.player_ammo;
    save_data["player"]["death_count"] = data.death_count;

    // Ship Parts
    save_data["ship_parts"]["total"] = data.total_ship_parts;
    save_data["ship_parts"]["collected"] = data.collected_ship_parts;

    // Items
    save_data["items"]["pool_size"] = data.item_pool_size;
    save_data["items"]["count"] = data.items.size();
    nlohmann::json item_array = nlohmann::json::array();

    for (const auto& item : data.items) {
        nlohmann::json item_json;
        item_json["id"] = item.id;
        item_json["type"] = item.item_type;
        item_json["x"] = item.grid_x;
        item_json["y"] = item.grid_y;
        item_array.push_back(item_json);
    }
    save_data["items"]["data"] = item_array;

    // Enemies
    save_data["enemies"]["pool_size"] = data.enemy_pool_size;
    save_data["enemies"]["count"] = data.enemies.size();
    nlohmann::json enemies_array = nlohmann::json::array();

    for (const auto& enemy : data.enemies) {
        nlohmann::json enemy_json;
        enemy_json["id"] = enemy.id;
        enemy_json["type"] = enemy.enemy_type;
        enemy_json["x"] = enemy.grid_x;
        enemy_json["y"] = enemy.grid_y;

        enemies_array.push_back(enemy_json);
    }
    save_data["enemies"]["data"] = enemies_array;


    // Spawners
    save_data["spawners"]["count"] = data.spawners.size();
    nlohmann::json spawners_array = nlohmann::json::array();
    for (const auto& spawner : data.spawners) {
        nlohmann::json spawner_json;
        spawner_json["id"] = spawner.id;
        spawner_json["type"] = spawner.enemy_type;
        spawner_json["active"] = spawner.is_active;
        spawner_json["x"] = spawner.grid_x;
        spawner_json["y"] = spawner.grid_y;

        spawners_array.push_back(spawner_json);
    }
    save_data["spawners"]["data"] = spawners_array;


    // Save
    std::string file_path;
    std::filesystem::path p(filename);
    if (p.is_absolute()) {
        // Full path
        file_path = filename;
    } else {
        // File name
        file_path = m_save_dir + filename;
    }

    std::ofstream file(file_path);
    if (file.is_open()) {
        file << save_data.dump(4);
        file.flush();
        file.close();
        std::cout << "[SaveManager] Game Saved! Save Located at: " << file_path << std::endl;
        return file_path;
    }

    std::cout << "[SaveManager] Failed to save game!" << std::endl;
    return "";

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

        // Dates
        save_data.creation_date = j["metadata"].value("created", "Unknown");
        save_data.last_played_date = j["metadata"].value("last_played", "Unknown");

        // World
        save_data.tile_map_x = j["world"]["width"].get<int>();
        save_data.tile_map_y = j["world"]["height"].get<int>();
        save_data.world_seed = j["world"]["seed"].get<long>();
        save_data.debug_mode = j["world"]["debug"].get<bool>();

        // Camera
        save_data.camera_mode = static_cast<CameraMode>(j["camera"]["mode"].get<int>());
        save_data.camera_zoom = j["camera"]["zoom"].get<float>();

        // Player
        save_data.player_x = j["player"]["x"].get<int>();
        save_data.player_y = j["player"]["y"].get<int>();
        save_data.player_spawn_x = j["player"]["spawn_x"].get<int>();
        save_data.player_spawn_y = j["player"]["spawn_y"].get<int>();
        save_data.player_health = j["player"]["health"].get<float>();
        save_data.player_oxygen = j["player"]["oxygen"].get<float>();
        save_data.player_alive = j["player"]["alive"].get<bool>();
        save_data.player_ammo = j["player"]["ammo"].get<int>();
        save_data.death_count = j["player"]["death_count"].get<int>();

        // Ship Parts
        save_data.total_ship_parts = j["ship_parts"]["total"].get<int>();
        save_data.collected_ship_parts = j["ship_parts"]["collected"].get<int>();

        // Items
        if (j.contains("items") && j["items"].is_object()) {
            save_data.item_count = j["items"].value("count", 0);
            save_data.item_pool_size = j["items"].value("pool_size", 0);


            if (j["items"].contains("data") && j["items"]["data"].is_array()) {
                auto& item_array = j["items"]["data"];

                save_data.items.reserve(item_array.size());
                for (const auto& item_json : j["items"]["data"]) {
                    ItemSaveData item_data;
                    item_data.id = item_json.value("id", 0);
                    item_data.item_type = item_json.value("type", "Unknown");
                    item_data.grid_x = item_json.value("x", 0);
                    item_data.grid_y = item_json.value("y", 0);

                    save_data.items.push_back(item_data);
                }
            }
        } else {
            save_data.item_count = 0;
            save_data.item_pool_size = 128;
            save_data.items.clear();
        }

        // Enemies
        if (j.contains("enemies") && j["enemies"].is_object()) {
            save_data.enemy_count = j["enemies"].value("count", 0);
            save_data.enemy_pool_size = j["enemies"].value("pool_size", 0);

            if (j["enemies"].contains("data") && j["enemies"]["data"].is_array()) {
                auto& enemies_array = j["enemies"]["data"];

                save_data.enemies.reserve(enemies_array.size());
                for (const auto& enemy_json : j["enemies"]["data"]) {
                    EnemySaveData enemy_data;
                    enemy_data.id = enemy_json.value("id", 0);
                    enemy_data.enemy_type = enemy_json.value("type", "Unknown");
                    enemy_data.grid_x = enemy_json.value("x", 0);
                    enemy_data.grid_y = enemy_json.value("y", 0);

                    save_data.enemies.push_back(enemy_data);
                }
            }
        } else {
            save_data.enemy_count = 0;
            save_data.enemy_pool_size = 128; // Create a new pool
            save_data.enemies.clear();
        }

        // Spawners
        if (j.contains("spawners") && j["spawners"].is_object()) {
            save_data.spawner_count = j["spawners"].value("count", 0);

            if (j["spawners"].contains("data") && j["spawners"]["data"].is_array()) {
                auto& spawners_array = j["spawners"]["data"];

                save_data.spawners.reserve(spawners_array.size());
                for (const auto& spawner_json : spawners_array) {
                    SpawnerSaveData spawn_data;
                    spawn_data.id = spawner_json.value("id", 0);
                    spawn_data.enemy_type = spawner_json.value("type", "Unknown");
                    spawn_data.is_active = spawner_json.value("is_active", false);
                    spawn_data.grid_x = spawner_json.value("x", 0);
                    spawn_data.grid_y = spawner_json.value("y", 0);

                    save_data.spawners.push_back(spawn_data);
                }
            }
        } else {
            save_data.spawner_count = 0;
            save_data.spawners.clear();
        }

        return save_data;
    } catch (const nlohmann::json::exception &e) {
        std::cerr << "[SaveManager] JSON Error: " << e.what() << std::endl;
        return std::nullopt;
    }
}


bool SaveManager::setSaveDirectory(const std::string& path) {
    try {

        std::filesystem::path save_path = std::filesystem::absolute(path);

        // Check if path exists and create if not
        if (!std::filesystem::exists(save_path)) {
            if (std::filesystem::create_directories(save_path)) {
                std::cout << "[SaveManager] Directory created successfully." << std::endl;
            }
        }

        if (std::filesystem::exists(save_path)) {
            save_path = std::filesystem::canonical(save_path);
        } else {
            return false;
        }

        // Check path is valid
        if (std::filesystem::is_directory(save_path)) {
            m_save_dir = save_path.make_preferred().string();

            // Makesure "/" is at the end
            if (!m_save_dir.empty() && m_save_dir.back() != '/' && m_save_dir.back() != '\\') {
                m_save_dir += "/";
            }

            return true;
        }

        return false;

    } catch (const  std::filesystem::filesystem_error& e) {
        std::cerr << "[SaveManager] Filesystem Error: " << e.what() << std::endl;
        return false;
    }
}

bool SaveManager::isSaveFiles() {
    // Check save dir exists
    if (!std::filesystem::exists(m_save_dir)) {
        if (!setSaveDirectory(m_save_dir)) {
            return false;
        }
    }

    // Check it's a folder
    if (!std::filesystem::is_directory(m_save_dir)) {
        std::cerr << "[SaveManager] Save Directory is not a folder!" << std::endl;
        return false;
    }

    // Check if the folder is empty
    try {
        return !std::filesystem::is_empty(m_save_dir);
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "[SaveManager] Error checking directory: " << e.what() << std::endl;
        return false;
    }
}


std::string SaveManager::getSaveFileName(bool is_autosave) {
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);

    std::tm bt{};

#ifdef _WIN32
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




