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

private:
	int getNextFreeID() const;


// Vars
private:
	int m_enemy_pool_size = 0;
	int m_next_free_id = 0;

	std::vector<EnemyData> m_enemy_pool;


};

#endif // ENEMYMANAGER_H