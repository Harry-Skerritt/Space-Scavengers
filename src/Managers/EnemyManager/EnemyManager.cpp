//
// Created by Harry Skerritt 20/03/2026
//

#include "EnemyManager.h"

#include <iostream>
#include <string>

EnemyManager::EnemyManager() {
	setPoolSize(m_enemy_pool_size);
}


// Enemy Pool
void EnemyManager::setPoolSize(int size) {
	m_enemy_pool_size = size;
	m_enemy_pool.reserve(m_enemy_pool_size);
}

void EnemyManager::initialisePool() {
	if (m_enemy_pool_size <= 0) {
		std::cerr << "[EnemyManager] Pool Size is 0 - skipping pool creation" << std::endl;
	}

	for (int i = 0; i < m_enemy_pool_size; i++) {
		EnemyData enemy_data;

		enemy_data.enemy_id = i;
		enemy_data.type = EnemyType::UNKNOWN;

		// Todo: Add this once EnemyObject is a thing
		//EnemyObject obj = std::make_unique<EnemyObject>();
		//enemy_data.object = std::move(obj);

		m_enemy_pool.emplace_back(std::move(enemy_data));
	}

	m_next_free_id = getNextFreeID();
	std::cout << "[EnemyManager] Next free pool id: " << std::to_string(m_next_free_id) << std::endl;
}

std::vector<EnemyData>& EnemyManager::getPool() {
	return m_enemy_pool;
}


// Enemies
bool EnemyManager::summonEnemy(EnemyType type, sf::Vector2i pos) {
	if (m_next_free_id <= m_enemy_pool_size) {
		auto& enemy = m_enemy_pool.at(m_next_free_id);
		enemy.pos = pos;
		enemy.type = type;
		
		m_next_free_id = getNextFreeID();
		return true;
	}

	return false;
}

void EnemyManager::destroyEnemy(int id) {
	for (auto& enemy : m_enemy_pool) {
		if (enemy.enemy_id == id) {
			enemy.type = EnemyType::UNKNOWN;
			enemy.pos = { -1000, -1000 };

			m_next_free_id = id;
		}
	}
}



// --- Private ---
int EnemyManager::getNextFreeID() {
	for (auto& const enemy : m_enemy_pool) {
		if (enemy.type == EnemyType::UNKNOWN) {
			return enemy.enemy_id;
		}
	}
}