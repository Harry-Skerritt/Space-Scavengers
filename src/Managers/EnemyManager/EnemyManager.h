//
// Created by Harry Skerritt on 20/03/2026
//

#ifndef ENEMYMANAGER_H
#define ENEMYMANAGER_H
#pragma once

#include "../../GameObjects/Base/GameObject.h"
#include "EnemyData.h"
#include "../../GameObjects/Player/Player.h"

class EnemyManager {
// Funcs
public:

	EnemyManager(const EnemyManager&) = delete;
	EnemyManager& operator=(const EnemyManager&) = delete;

	static EnemyManager& getInstance() {
		static EnemyManager instance;
		return instance;
	}

	void update(float dt) const;
	void render(sf::RenderWindow* window) const;


	// Enemy Pool
	void setPoolSize(int size);
	void initialisePool(SharedContext* context, TileMap* tile_map);
	std::vector<EnemyData>& getPool();
	[[nodiscard]] int nextID() const { return m_next_free_id; }

	// Actual Enemies
	bool summonEnemy(EnemyType type, sf::Vector2i grid_pos, Player* player_target, SharedContext* context, TileMap* tile_map);
	void destroyEnemy(int id);


private:
	int getNextFreeID() const;


// Vars
private:
	EnemyManager();
	int m_enemy_pool_size = 128;
	int m_next_free_id = 0;

	std::vector<EnemyData> m_enemy_pool;


};

#endif // ENEMYMANAGER_H