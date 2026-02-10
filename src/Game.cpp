
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
	: window(game_window), tilemap(WORLD_SIZE, WORLD_SIZE)
{
	srand(time(NULL));

	tilemap.load_tileset("/Volumes/Data/Uni/TopDownGame/Data/Images/kenney_tiny-town/Tilemap/tilemap_packed.png", 16.0);
}

Game::~Game()
{

}

bool Game::init()
{
	// Debug - Make grid a checkerboard
	for (int y = 0; y < WORLD_SIZE; y++) {
		for (int x = 0; x < WORLD_SIZE; x++) {
			int val = (x + y) % 4;
			int tile_id = (val > 2) ? (4 - val) : val;

			tilemap.setTile(x, y, tile_id);
		}
	}

	return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
	tilemap.render_grid(window, sf::RenderStates::Default);
}



