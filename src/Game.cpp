
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
	: window(game_window)//, tilemap(WORLD_SIZE, WORLD_SIZE)
{
	srand(time(NULL));
	//main_tileset.loadTexture("/Volumes/Data/Uni/TopDownGame/Data/Images/kenney_tiny-town/Tilemap/tilemap_packed.png", { 16, 16 });
	//tilemap.setTileset(main_tileset, TileLayer::Background);
}

Game::~Game()
{

}

bool Game::init()
{
	/*
	// Debug - Make grid a checkerboard
	for (int y = 0; y < WORLD_SIZE; y++) {
		for (int x = 0; x < WORLD_SIZE; x++) {
			int val = (x + y) % 4;
			int tile_id = (val > 2) ? (4 - val) : val;

			//tilemap.setTile(x, y, 0, TileLayer::Background);
		}
	}
	*/

	return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
	window.setView(window.getDefaultView());

	sf::RectangleShape test(sf::Vector2f(200.f, 200.f));
    test.setFillColor(sf::Color::Red);
    test.setPosition(80.f, 80.f);
    window.draw(test);

	//tilemap.render_grid(window, sf::RenderStates::Default);
}



