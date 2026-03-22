//
// Created by Harry Skerritt 20/03/2026
//

#include "EnemyManager.h"

#include <iostream>
#include <string>
#include <random>

#include "../../Tools.h"
#include "../../GameObjects/Enemies/AlienEnemy/AlienEnemy.h"
#include "../../GameObjects/Enemies/Base/EnemyObject.h"
#include "../../GameObjects/Enemies/MartianEnemy/MartianEnemy.h"

void EnemyManager::update(float dt) const {
	for (const auto& enemy : m_enemy_pool) {
		if (enemy.type != EnemyType::UNKNOWN) {
			enemy.object->update(dt);
		}
	}
}

void EnemyManager::render(sf::RenderWindow *window) const {
	for (const auto& enemy : m_enemy_pool) {
		if (enemy.type != EnemyType::UNKNOWN) {
			window->draw(*enemy.object);
		}
	}
}



// Enemy Pool
void EnemyManager::setPoolSize(const int size) {
	m_enemy_pool_size = size;
	m_enemy_pool.reserve(m_enemy_pool_size);
}

void EnemyManager::initialisePool(SharedContext* context, TileMap* tile_map) {
	clearPool();
	if (m_enemy_pool_size <= 0) {
		std::cerr << "[EnemyManager] Pool Size is 0 - skipping pool creation" << std::endl;
	}

	for (int i = 0; i < m_enemy_pool_size; i++) {
		EnemyData enemy_data;

		enemy_data.enemy_id = i;
		enemy_data.type = EnemyType::UNKNOWN;

		auto obj = std::make_unique<EnemyObject>(context, tile_map);
		obj->setEnemyID(i);

		enemy_data.object = std::move(obj);

		m_enemy_pool.emplace_back(std::move(enemy_data));
	}

	m_next_free_id = getNextFreeID();
	std::cout << "[EnemyManager] Next free pool id: #" << std::to_string(m_next_free_id) << std::endl;
}

std::vector<EnemyData>& EnemyManager::getPool() {
	return m_enemy_pool;
}


// Enemies
bool EnemyManager::summonEnemy(const EnemyType type, const sf::Vector2i grid_pos, Player* player_target, SharedContext* context, TileMap* tile_map) {
	if (m_next_free_id != -1) {
		auto& enemy = m_enemy_pool.at(m_next_free_id);
		int curr_id = enemy.enemy_id;
		enemy.pos = grid_pos;
		enemy.type = type;

		if (type == EnemyType::ALIEN) {
			enemy.object = std::make_unique<AlienEnemy>(context, tile_map);
		}
		else if (type == EnemyType::MARTIAN) {
			enemy.object = std::make_unique<MartianEnemy>(context, tile_map);
		}
		else {
			std::cerr << "[EnemyManager] Unknown Enemy type" << std::endl;
		}

		if (enemy.object) {
			enemy.object->setGridPos(grid_pos);
			enemy.object->setEnemySpawn(grid_pos);
			enemy.object->setMovementTarget(player_target);
			enemy.object->setEnemyID(curr_id);
		}

		if (context->debug_mode)
			std::cout << "[EnemyManager] Enemy successfully summoned with ID: " << enemy.enemy_id << " and type: " << Tools::enemyTypeToString(enemy.type) << std::endl;

		
		m_next_free_id = getNextFreeID();
		return true;
	}

	if (context->debug_mode)
		std::cerr << "[EnemyManager] Could not summon enemy: No ID's left" << std::endl;
	return false;
}

void EnemyManager::destroyEnemy(const int id) {
	if (id >= 0 && id < m_enemy_pool.size()) {
		auto& enemy = m_enemy_pool[id];
		enemy.type = EnemyType::UNKNOWN;
		enemy.pos = { -1000, -1000 };
		enemy.object->setGridPos(enemy.pos);
		enemy.object->setMovementTarget(nullptr);
		m_next_free_id = id;
	}
}


// Saves
void EnemyManager::fillEnemySaveData(SaveData &data) const {
	data.enemies.clear();
	data.enemy_pool_size = getPoolSize();

	for (const auto& enemy : m_enemy_pool) {
		if (enemy.object && enemy.type != EnemyType::UNKNOWN) {
			EnemySaveData enemy_data;
			enemy_data.id = enemy.enemy_id;
			enemy_data.enemy_type = Tools::enemyTypeToString(enemy.type);
			enemy_data.grid_x = enemy.object->getGridPos().x;
			enemy_data.grid_y = enemy.object->getGridPos().y;

			data.enemies.push_back(enemy_data);
		}
	}
	data.enemy_count = static_cast<int>(data.enemies.size());
}


void EnemyManager::loadEnemiesFromSave(SaveData &data, SharedContext *context) {
	clearPool();
	setPoolSize(data.enemy_pool_size);
	initialisePool(context, context->tilemap);

	if (context->debug_mode)
		std::cout << "[EnemyManager] Loading " << data.enemies.size() << " enemies from save." << std::endl;

	for (const auto& enemy_data : data.enemies) {
		if (enemy_data.enemy_type == "Alien") {
			if (context->debug_mode)
				std::cout << "[EnemyManager] Spawning Alien at " << enemy_data.grid_x << ", " << enemy_data.grid_y << std::endl;

			summonEnemy(
				EnemyType::ALIEN,
				{ enemy_data.grid_x, enemy_data.grid_y },
				context->player, context, context->tilemap);
		}
		else if (enemy_data.enemy_type == "Martian") {
			if (context->debug_mode)
				std::cout << "[EnemyManager] Spawning Martian at " << enemy_data.grid_x << ", " << enemy_data.grid_y << std::endl;

			summonEnemy(
				EnemyType::MARTIAN,
				{ enemy_data.grid_x, enemy_data.grid_y },
				context->player, context, context->tilemap);
		}
		else {
			if (context->debug_mode)
				std::cerr << "[EnemyManager] Unknown item type in save: " << enemy_data.enemy_type << std::endl;
		}
	}
}


// --- Spawners ---
void EnemyManager::addSpawner(EnemySpawner spawner) {
	if (spawner.spawner_id < 0) {
		spawner.spawner_id = m_next_spawner_id++;
	}else {
		if (spawner.spawner_id >= m_next_spawner_id) {
			m_next_spawner_id = spawner.spawner_id + 1;
		}
	}

	m_enemy_spawners.push_back(spawner);
}

void EnemyManager::updateSpawners(SharedContext* context, float dt) {
	std::mt19937 gen(std::random_device{}());

	for (auto& spawner : m_enemy_spawners) {
		spawner.spawn_timer -= dt;

		// Check if the spawner can spawn
		const int enemies_surrounding = context->tilemap->countEnemiesInRadius(spawner.pos, spawner.spawner_radius);
		spawner.spawner_active = (enemies_surrounding < spawner.max_enemies_surrounding);

		// Actually Spawn
		if (spawner.spawner_active && spawner.spawn_timer <= 0.0f) {
			spawner.spawn_timer = 10.0f;

			float roll = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
			if (roll <= spawner.spawn_chance) {
				std::uniform_int_distribution<int> x_dist(-spawner.spawner_radius, spawner.spawner_radius);
				std::uniform_int_distribution<int> y_dist(-spawner.spawner_radius, spawner.spawner_radius);

				int spawn_x = spawner.pos.x + x_dist(gen);
				int spawn_y = spawner.pos.y + y_dist(gen);

				if (context->tilemap->inBounds(spawn_x, spawn_y) &&
					!context->tilemap->getTile(spawn_x, spawn_y)->is_solid) {

					summonEnemy(spawner.type, {spawn_x, spawn_y}, context->player, context, context->tilemap);

					if (context->debug_mode)
						std::cout << "[Spawner] Summoned " << Tools::enemyTypeToString(spawner.type) << " at " << spawn_x << "," << spawn_y << std::endl;
				 }
			}
		}
	}
}

// Saves
void EnemyManager::fillSpawnerSaveData(SaveData &data) const {
	data.spawners.clear();

	for (const auto& spawner : m_enemy_spawners) {
		if (spawner.type != EnemyType::UNKNOWN) {
			SpawnerSaveData spawner_data;
			spawner_data.id = spawner.spawner_id;
			spawner_data.enemy_type = Tools::enemyTypeToString(spawner.type);
			spawner_data.is_active = spawner.spawner_active;
			spawner_data.grid_x = spawner.pos.x;
			spawner_data.grid_y = spawner.pos.y;

			data.spawners.push_back(spawner_data);
		}
	}

	data.spawner_count = static_cast<int>(data.spawners.size());
}

void EnemyManager::loadSpawnerFromSave(SaveData &data, SharedContext *context) {
	clearSpawners();
	m_enemy_spawners.reserve(data.spawners.size());

	if (context->debug_mode)
		std::cout << "[EnemyManager] Loading " << data.spawners.size() << " spawners from save." << std::endl;

	for (const auto& spawner : data.spawners) {
		if (spawner.enemy_type == "Alien") {
			if (context->debug_mode)
				std::cout << "[EnemyManager] Adding Alien spawner at " << spawner.grid_x << ", " << spawner.grid_y << std::endl;

			EnemySpawner enemy_spawner;
			enemy_spawner.spawner_id = spawner.id;
			enemy_spawner.type = EnemyType::ALIEN;
			enemy_spawner.spawner_active = spawner.is_active;
			enemy_spawner.pos = { spawner.grid_x, spawner.grid_y };

			enemy_spawner.spawn_chance = 0.15f;
			enemy_spawner.spawner_radius = 6;
			enemy_spawner.max_enemies_surrounding = 6;

			if (context->debug_mode)
				context->tilemap->setTile(spawner.grid_x, spawner.grid_y, { 7, -1, false });

			addSpawner(enemy_spawner);
		}
		else if (spawner.enemy_type == "Martian") {
			if (context->debug_mode)
				std::cout << "[EnemyManager] Adding Martian spawner at " << spawner.grid_x << ", " << spawner.grid_y << std::endl;

			EnemySpawner enemy_spawner;
			enemy_spawner.spawner_id = spawner.id;
			enemy_spawner.type = EnemyType::MARTIAN;
			enemy_spawner.spawner_active = spawner.is_active;
			enemy_spawner.pos = { spawner.grid_x, spawner.grid_y };

			enemy_spawner.spawn_chance = 0.2f;
			enemy_spawner.spawner_radius = 6;
			enemy_spawner.max_enemies_surrounding = 6;

			if (context->debug_mode)
				context->tilemap->setTile(spawner.grid_x, spawner.grid_y, { 7, -1, false });

			addSpawner(enemy_spawner);
		}
		else {
			if (context->debug_mode)
				std::cerr << "[GameState] Unknown spawner type in save: " << spawner.enemy_type << std::endl;
		}
	}
}




// --- Private ---
int EnemyManager::getNextFreeID() const {
	for (const auto& enemy : m_enemy_pool) {
		if (enemy.type == EnemyType::UNKNOWN) {
			return enemy.enemy_id;
		}
	}
	return -1;
}
