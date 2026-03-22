//
// Created by Harry Skerritt on 22/03/2026.
//

#include "CollectableManager.h"

#include <iostream>
#include <string>

#include "../../Tools.h"
#include "../../GameObjects/Collectables/Base/Collectable.h"
#include "../../GameObjects/Collectables/AmmoPickup/AmmoPickup.h"
#include "../../GameObjects/Collectables/MedPack/MedPack.h"
#include "../../GameObjects/Collectables/OxygenTank/OxygenTank.h"


void CollectableManager::update(float dt) const {
    for (const auto& item : m_collectable_pool) {
        if (item.type != CollectableTypes::UNKNOWN) {
            item.object->update(dt);
        }
    }
}

void CollectableManager::render(sf::RenderWindow *window) const {
    for (const auto& item : m_collectable_pool) {
        if (item.type != CollectableTypes::UNKNOWN) {
            window->draw(*item.object);
        }
    }
}


// Collectable Pool
void CollectableManager::setPoolSize(int size) {
    m_collectable_pool_size = size;
    m_collectable_pool.reserve(m_collectable_pool_size);
}

void CollectableManager::initialisePool(SharedContext *context) {
    clearPool();
    if (m_collectable_pool_size <= 0) {
        std::cerr << "[CollectableManager] Pool Size is 0 - skipping pool creations" << std::endl;
    }

    for (int i = 0; i < m_collectable_pool_size; i++) {
        CollectableData item_data;

        item_data.collectable_id = i;
        item_data.type = CollectableTypes::UNKNOWN;

        auto obj = std::make_unique<Collectable>(context);
        obj->setCollectableID(i);

        item_data.object = std::move(obj);

        m_collectable_pool.push_back(std::move(item_data));
    }

    m_next_free_id = getNextFreeID();
    std::cout << "[CollectableManager] Next free pool id: #" << std::to_string(m_next_free_id) << std::endl;
}

std::vector<CollectableData> &CollectableManager::getPool() {
    return m_collectable_pool;
}


// Collectables
bool CollectableManager::summonCollectable(CollectableTypes type, sf::Vector2i grid_pos, SharedContext *context) {
    if (m_next_free_id != -1) {
        auto& item = m_collectable_pool.at(m_next_free_id);
        int curr_id = item.collectable_id;
        item.pos = grid_pos;
        item.type = type;

        if (type == CollectableTypes::OXYGEN) {
            item.object = std::make_unique<OxygenTank>(context);
        }
        else if (type == CollectableTypes::HEALTH) {
            item.object = std::make_unique<MedPack>(context);
        }
        else if (type == CollectableTypes::AMMO) {
            item.object = std::make_unique<AmmoPickup>(context);
        }
        else if (type == CollectableTypes::SHIP_PARTS) {
            std::cout << "Ship parts" << std::endl;
        }
        else {
            std::cerr << "[CollectableManager] Unknown Collectable type" << std::endl;
        }

        if (item.object) {
            item.object->setCollectableID(curr_id);
            item.object->setGridPos(grid_pos);
        }

        if (context->debug_mode)
            std::cout << "[CollectableManager] Item successfully summoned with ID: " << item.collectable_id << " and type: " << Tools::collectableTypeToString(item.type) << std::endl;

        m_next_free_id = getNextFreeID();
        return true;
    }

    if (context->debug_mode)
        std::cerr << "[CollectableManager] Could not summon item: No ID's left" << std::endl;

    return false;
}

void CollectableManager::destroyCollectable(int id) {
    if (id >= 0 && id < m_collectable_pool.size()) {
        auto& item = m_collectable_pool.at(id);
        item.type = CollectableTypes::UNKNOWN;
        item.pos = { -1000, -1000 };
        item.object->setGridPos(item.pos);
        m_next_free_id = id;
    }
}


// --- Private ---
int CollectableManager::getNextFreeID() const {
    for (const auto& item : m_collectable_pool) {
        if (item.type == CollectableTypes::UNKNOWN) {
            return item.collectable_id;
        }
    }
    return -1;
}






