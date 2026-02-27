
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
	// Camera Panning
	if (is_camera_panning) {
		const sf::Vector2i current_mouse_pos = sf::Mouse::getPosition(window);
		const sf::Vector2f delta = window.mapPixelToCoords(last_mouse_pos, camera) -
							 window.mapPixelToCoords(current_mouse_pos, camera);

		camera.move(delta);
		last_mouse_pos = current_mouse_pos;
	}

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
	if (key == sf::Keyboard::R) generator.runGeneration(10);
}

// Mouse Events
void Game::handleMouseButtons(const sf::Event& event) {
	if (event.type == sf::Event::MouseButtonPressed) {
		// Handle Camera Panning
		if (event.mouseButton.button == sf::Mouse::Middle) {
			is_camera_panning = true;
			last_mouse_pos = sf::Mouse::getPosition(window);
		}
	}

	if (event.type == sf::Event::MouseButtonReleased) {
		// Handle Camera Panning
		if (event.mouseButton.button == sf::Mouse::Middle) {
			is_camera_panning = false;
		}
	}
}

void Game::handleMouseMove(const int x, const int y) {
	// Handle grid hovering
	const sf::Vector2f world_pos = window.mapPixelToCoords({x, y}, camera);
	sf::Vector2i grid_pos = tilemap.worldToGrid(world_pos);

	if (grid_pos != last_hovered_tile) {

		if (tilemap.in_bounds(last_hovered_tile.x, last_hovered_tile.y)) {
			tilemap.setTileHovered(last_hovered_tile.x, last_hovered_tile.y, false);
		}

		if (tilemap.in_bounds(grid_pos.x, grid_pos.y)) {
			tilemap.setTileHovered(grid_pos.x, grid_pos.y, true);
		}

		last_hovered_tile = grid_pos;
	}
}

void Game::handleMouseScrolled(float delta) {
	// Handle Camera Zooming
	if (delta > 0) {
		camera.zoom(0.9f);
	} else if (delta < 0) {
		camera.zoom(1.1f);
	}
}







