
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
	: window(game_window), tilemap(WORLD_SIZE, WORLD_SIZE) {
	srand(time(NULL));
}

Game::~Game()
{

}

bool Game::init()
{
	// Debug - Make grid a checkerboard
	for (int y = 0; y < WORLD_SIZE; y++) {
		for (int x = 0; x < WORLD_SIZE; x++) {
			if ((y + x) % 2 == 0) {
				tilemap.setTile(x, y, 1);
			} else {
				tilemap.setTile(x, y, 0);
			}
		}
	}

	return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
	for (int y = 0; y < WORLD_SIZE; y++) {
		for (int x = 0; x < WORLD_SIZE; x++) {

			sf::RectangleShape tile(
				sf::Vector2f(TileMap::get_tile_size(), TileMap::get_tile_size()));

			tile.setPosition(
				static_cast<float>(x) * TileMap::get_tile_size(),
				static_cast<float>(y) * TileMap::get_tile_size()
				);

			if (tilemap.getTile(x, y)->background_id == 0) {
				tile.setFillColor(sf::Color::White);
			}
			else if (tilemap.getTile(x, y)->background_id == 1) {
				tile.setFillColor(sf::Color(230, 85, 157));
			}

			window.draw(tile);
		}
	}
}



