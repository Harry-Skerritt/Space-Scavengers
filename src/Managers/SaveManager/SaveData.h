//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef SAVEDATA_H
#define SAVEDATA_H
#pragma once

#include <string>
#include "../../World/Camera.h"

struct ItemSaveData {
    int id;
    std::string item_type;
    int grid_x;
    int grid_y;
};

struct EnemySaveData {
    int id;
    std::string enemy_type;
    int grid_x;
    int grid_y;
};

struct SpawnerSaveData {
    int id;
    std::string enemy_type;
    bool is_active;
    int grid_x;
    int grid_y;

};

struct LoadData {
    int slot_no = 0;
    std::string creation_date = "";
    std::string last_played_date = "";
    std::string file_name = "";
};

struct SaveData {
    // Dates
    std::string creation_date = "";
    std::string last_played_date = "";

    // World
    int tile_map_x = 0;
    int tile_map_y = 0;
    long world_seed = 0;
    bool debug_mode = false;

    // Camera
    CameraMode camera_mode = CameraMode::PANNING;
    float camera_zoom = 0.0f;

    // Player
    int player_x = 0;
    int player_y = 0;
    int player_spawn_x = 0;
    int player_spawn_y = 0;
    float player_health = 0.0f;
    float player_oxygen = 0.0f;
    int player_ammo = 0;
    bool player_alive = false;
    int death_count = 0;

    // Ship Parts
    int total_ship_parts = 0;
    int collected_ship_parts = 0;

    // Items
    int item_pool_size = 0;
    int item_count = 0 ;
    std::vector<ItemSaveData> items = {};

    // Enemies
    int enemy_pool_size = 0;
    int enemy_count = 0;
    std::vector<EnemySaveData> enemies = {};

    // Enemy Spawners
    int spawner_count = 0;
    std::vector<SpawnerSaveData> spawners = {};
};

#endif //SAVEDATA_H
