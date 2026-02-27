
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
// Funcs
public:
	Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render();

	void handleResize(float width, float height);

	void handleKey(sf::Keyboard::Key key, float dt);
	void handleMouseButtons(const sf::Event& event);
	void handleMouseMove(int x, int y);
	void handleMouseScrolled(float delta);

// Vars
private:
	sf::RenderWindow& window;
	sf::View camera;

	// World & Tile Map
	TileMap tilemap;
	static constexpr int WORLD_SIZE = 100;
	Tileset main_tileset;
	ProceduralGenerator generator;

	// Mouse - Camera
	sf::Vector2i last_hovered_tile = {-1, -1};
	bool is_camera_panning = false;
	sf::Vector2i last_mouse_pos;
};

#endif // PLATFORMER_GAME_H
