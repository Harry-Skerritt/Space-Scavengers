
#ifndef PLATFORMER_GAME_H
#define PLATFORMER_GAME_H
#pragma once

#include <SFML/Graphics.hpp>

#include "Tilemap/TileMap.h"
#include "Tileset/Tileset.h"

class Game
{
public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();

private:
	sf::RenderWindow& window;

	//TileMap tilemap;
	static constexpr int WORLD_SIZE = 32;
	Tileset main_tileset;



};

#endif // PLATFORMER_GAME_H
