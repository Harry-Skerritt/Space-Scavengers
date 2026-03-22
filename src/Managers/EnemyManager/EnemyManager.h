//
// Created by Harry Skerritt on 20/03/2026
//

#ifndef ENEMYMANAGER_H
#define ENEMYMANAGER_H
#pragma once

#include "../../GameObjects/Base/GameObject.h"
#include "EnemyData.h"
#include "../../GameObjects/Player/Player.h"
#include "../SaveManager/SaveData.h"

class EnemyManager {
// Funcs
public:

	void update(float dt) const;
	void render(sf::RenderWindow* window) const;


	// Enemy Pool
	void setPoolSize(int size);
	void initialisePool(SharedContext* context, TileMap* tile_map);
	std::vector<EnemyData>& getPool();
	void clearPool() { m_enemy_pool.clear(); }
	[[nodiscard]] int nextID() const { return m_next_free_id; }
	[[nodiscard]] int getPoolSize() const { return m_enemy_pool_size; }

	// Actual Enemies
	bool summonEnemy(EnemyType type, sf::Vector2i grid_pos, Player* player_target, SharedContext* context, TileMap* tile_map);
	void destroyEnemy(int id);

	void fillEnemySaveData(SaveData& data) const;
	void loadEnemiesFromSave(SaveData& data, SharedContext* context);

	// Spawners
	void addSpawner(EnemySpawner spawner);
	std::vector<EnemySpawner>& getSpawners() { return m_enemy_spawners; }
	void updateSpawners(SharedContext* context, float dt);
	void clearSpawners() { m_enemy_spawners.clear(); }

	void fillSpawnerSaveData(SaveData& data) const;
	void loadSpawnerFromSave(SaveData& data, SharedContext* context);

private:
	int getNextFreeID() const;


// Vars
private:
	// Enemy Pool
	int m_enemy_pool_size = 0;
	int m_next_free_id = 0;
	std::vector<EnemyData> m_enemy_pool;

	// Enemy Spawners
	std::vector<EnemySpawner> m_enemy_spawners;
	int m_next_spawner_id = 0;


};

#endif // ENEMYMANAGER_H