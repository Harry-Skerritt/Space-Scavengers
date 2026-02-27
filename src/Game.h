
#ifndef PLATFORMER_GAME_H
#define PLATFORMER_GAME_H
#pragma once

#include <SFML/Graphics.hpp>

#include "World/Tilemap/TileMap.h"
#include "World/Tileset/Tileset.h"
#include "World/Procedural/ProceduralGenerator.h"

#include "Types.h"

class Game
{
public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();

	void handleResize(float width, float height);

	void handleKey(sf::Keyboard::Key key, float dt);
	void handleMousePressed(sf::Mouse::Button button);
	void handleMouseMove(int x, int y);
	void handleMouseScrolled(float delta);

private:
	sf::RenderWindow& window;
	sf::View camera;

	TileMap tilemap;
	static constexpr int WORLD_SIZE = 1000;
	Tileset main_tileset;

	sf::Vector2i m_last_hovered_tile = {-1, -1};

	ProceduralGenerator generator;



};

#endif // PLATFORMER_GAME_H
