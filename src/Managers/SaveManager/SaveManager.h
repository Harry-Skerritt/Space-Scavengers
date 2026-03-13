//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H
#include <vector>

#include "../../GameObjects/GameObject.h"

struct SaveData {
    // World
    int tile_map_x;
    int tile_map_y;
    long world_seed;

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
    void saveGame(const std::string& filename, SaveData& data);
    SaveData loadGame(const std::string& filename);

    void setSaveDirectory(std::string);


// Vars
private:
    std::string m_save_dir = "../Data/Saves/";
};



#endif //SAVEMANAGER_H
