//
// Created by Harry Skerritt on 20/03/2026
//

#ifndef ENEMYMANAGER_H
#define ENEMYMANAGER_H
#pragma once

#include "../../GameObjects/Base/GameObject.h"
#include "EnemyData.h"

class EnemyManager {
// Funcs
public:

	EnemyManager(const EnemyManager&) = delete;
	EnemyManager& operator=(const EnemyManager&) = delete;

	static EnemyManager& getInstance() {
		static EnemyManager instance;
		return instance;
	}


	// Enemy Pool
	void setPoolSize(int size);
	void initialisePool();
	std::vector<EnemyData>& getPool();
	int nextID() { return m_next_free_id; }

	// Actual Enemies
	bool summonEnemy(EnemyType type, sf::Vector2i grid_pos);
	void destroyEnemy(int id);


private:
	int getNextFreeID();


// Vars
private:
	EnemyManager();
	int m_enemy_pool_size = 128;
	int m_next_free_id = 0;

	std::vector<EnemyData> m_enemy_pool;


};

#endif // ENEMYMANAGER_H