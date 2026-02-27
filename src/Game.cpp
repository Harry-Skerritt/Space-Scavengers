
#include "Game.h"
#include <iostream>


Game::Game(sf::RenderWindow& game_window)
	: window(game_window), tilemap(WORLD_SIZE, WORLD_SIZE)
{
	srand(time(NULL));
	main_tileset.loadTexture("../Data/Images/kenney_tiny-town/Tilemap/tilemap_packed.png", { 16, 16 });
	tilemap.setTileset(main_tileset, TileLayer::Background);
}

Game::~Game()
{

}

bool Game::init()
{
	// Camera Init
	auto window_size = static_cast<sf::Vector2f>(window.getSize());
	handleResize(window_size.x, window_size.y);


	// World Generator
	generator.setTilemap(&tilemap);
	generator.setTiles(0, 25);
	generator.setFillPercent(0.55f);
	generator.runGeneration(10);


	return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
	// Main Game
	window.setView(camera);
	tilemap.render_grid(window, sf::RenderStates::Default);



	// UI
	window.setView(window.getDefaultView());
}


void Game::handleResize(const float width, const float height) {
	camera.setSize(width, height);
	camera.setCenter(width / 2.f, height / 2.f);
}

void Game::handleKey(sf::Keyboard::Key key, float dt) {
	if (key == sf::Keyboard::W) camera.move(0, -200 * dt);
	if (key == sf::Keyboard::S) camera.move(0, 200 * dt);
	if (key == sf::Keyboard::A) camera.move(-200, 0 * dt);
	if (key == sf::Keyboard::D) camera.move(200, 0 * dt);

	if (key == sf::Keyboard::R) generator.runGeneration(10);
}

// Mouse Events
void Game::handleMousePressed(sf::Mouse::Button button) {

}

void Game::handleMouseMove(const int x, const int y) {
	const sf::Vector2f world_pos = window.mapPixelToCoords({x, y}, camera);
	sf::Vector2i grid_pos = tilemap.worldToGrid(world_pos);

	if (grid_pos != m_last_hovered_tile) {

		if (tilemap.in_bounds(m_last_hovered_tile.x, m_last_hovered_tile.y)) {
			tilemap.setTileHovered(m_last_hovered_tile.x, m_last_hovered_tile.y, false);
		}

		if (tilemap.in_bounds(grid_pos.x, grid_pos.y)) {
			tilemap.setTileHovered(grid_pos.x, grid_pos.y, true);
		}

		m_last_hovered_tile = grid_pos;
	}
}

void Game::handleMouseScrolled(float delta) {
	// Handle Camera Zooming
	if (delta > 0) {
		// Scrolling up
		camera.zoom(0.9f);
	} else if (delta < 0) {
		// Scrolling Down
		camera.zoom(1.1f);
	}
}




