//
// Created by Harry Skerritt on 20/03/2026
//

#ifndef ENEMYDATA_H
#define ENEMYDATA_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../../GameObjects/Enemies/Base/EnemyObject.h"

enum class EnemyType {
	UNKNOWN = 0,
	ALIEN,
	MARTIAN,
};

struct EnemyData {
	int enemy_id = 0;
	EnemyType type = EnemyType::UNKNOWN;
	std::unique_ptr<EnemyObject> object = nullptr;
	sf::Vector2i pos = sf::Vector2i(0, 0);
};


#endif // ENEMY_DATA_H