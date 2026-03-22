//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H
#pragma once

#include <vector>
#include <chrono>
#include <format>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <fstream>
#include <iostream>

#include <nlohmann/json.hpp>

#include "../../GameObjects/Base/GameObject.h"
#include "SaveData.h"



class SaveManager {
// Funcs
public:
    SaveManager(const SaveManager&) = delete;
    SaveManager& operator=(const SaveManager&) = delete;

    static SaveManager& getInstance() {
        static SaveManager instance;
        return instance;
    }

    std::string saveGame(const std::string& filename, SaveData& data, bool existing_save = false) const;
    [[nodiscard]] std::optional<SaveData> loadGame(const std::string& filename) const;

    bool setSaveDirectory(const std::string& path);
    [[nodiscard]] std::string getSaveDirectory() const { return m_save_dir; };
    bool isSaveFiles();

    std::string getSaveFileName(bool is_autosave = false);


// Vars
private:
    SaveManager();
    std::string m_save_dir = "../Data/Saves/";
};



#endif //SAVEMANAGER_H
