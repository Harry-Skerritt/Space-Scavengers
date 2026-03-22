//
// Created by Harry Skerritt on 22/03/2026.
//

#ifndef COLLECTABLEMANAGER_H
#define COLLECTABLEMANAGER_H
#pragma once

#include <SFML/Graphics.hpp>
#include "CollectableData.h"
#include "../SaveManager/SaveData.h"


class CollectableManager {
// Funcs
public:

    void update(float dt) const;
    void render(sf::RenderWindow* window) const;

    // Collectable Pool
    void setPoolSize(int size);
    void initialisePool(SharedContext* context);
    std::vector<CollectableData>& getPool();
    void clearPool() { m_collectable_pool.clear(); }
    [[nodiscard]] int nextID() const { return m_next_free_id; }
    [[nodiscard]] int getPoolSize() const { return m_collectable_pool_size; }

    // Collectables
    bool summonCollectable(CollectableTypes type, sf::Vector2i grid_pos, SharedContext* context);
    void destroyCollectable(int id);

    void fillSaveData(SaveData& data) const;
    void loadFromSave(SaveData& data, SharedContext* context);

private:
    int getNextFreeID() const;

// Vars
private:
    int m_collectable_pool_size = 0;
    int m_next_free_id = 0;

    std::vector<CollectableData> m_collectable_pool;


};



#endif //COLLECTABLEMANAGER_H
