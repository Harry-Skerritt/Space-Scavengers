
#include "Game.h"
#include <iostream>

#include "States/GameState/GameState.h"


Game::Game(sf::RenderWindow& game_window)
	: window(game_window)
{
	srand(time(NULL));
}

Game::~Game() {}

bool Game::init()
{
	// Load Textures
	textures.loadTexture("main-tileset", "../Data/Images/kenney_tiny-town/Tilemap/tilemap_packed.png");

	//textures.loadTexture("player-idle", "../Data/Images/kenney_tooncharacters1/Robot/Poses/character_robot_idle.png");
	textures.loadTexture("player-main", "../Data/Images/Player/player_main-blue.png");
	textures.loadTexture("player-shadow", "../Data/Images/Player/static_shadow.png");

	// Create Context
	shared_context.window = &window;
	shared_context.textures = &textures;
	shared_context.tilemap_size = {WORLD_SIZE, WORLD_SIZE};

	// Create States
	state_manager.pushState(std::make_unique<GameState>(&shared_context));


	return true;
}

void Game::update(float dt)
{
	current_state = state_manager.getCurrentState();


	if (current_state) {
		current_state->update(dt);
	}


}

void Game::render() const {
	if (current_state)
		current_state->render(window);


	// UI
	window.setView(window.getDefaultView());
}


// --- Event Handlers ---
void Game::handleResize(const float width, const float height) const {
	if (current_state)
		current_state->handleResize(width, height);
}

void Game::handleKey(sf::Keyboard::Key key, float dt) const {
	if (current_state)
		current_state->handleKey(key, dt);
}

// Mouse Events
void Game::handleMouseButtons(const sf::Event& event) const {
	if (current_state)
		current_state->handleMouseButtons(event);

}

void Game::handleMouseMove(const int x, const int y) const {
	if (current_state)
		current_state->handleMouseMove(x, y);

}

void Game::handleMouseScrolled(float delta) const {
	if (current_state)
		current_state->handleMouseScrolled(delta);

}







