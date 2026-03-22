
#include "Game.h"
#include <iostream>

#include "States/GameOverState/GameOverState.h"
#include "States/GameState/GameState.h"
#include "States/MainMenuState/MainMenuState.h"
#include "States/PauseMenuState/PauseMenuState.h"


Game::Game(sf::RenderWindow& game_window)
	: window(game_window), custom_cursor(&shared_context) {
	srand(time(NULL));
}

Game::~Game() {}

bool Game::init()
{
	loadTextures();
	loadFonts();
	loadAudio();
	loadShaders();

	std::cout << "### GAME LOADED ###\n" << std::endl;


	// Create Context
	shared_context.window = &window;
	shared_context.textures = &textures;
	shared_context.fonts = &fonts;
	shared_context.shaders = &shaders;
	shared_context.enemy_manager = &enemies;
	shared_context.collectable_manager = &collectables;

	shared_context.tilemap_size = {WORLD_SIZE, WORLD_SIZE};
	shared_context.state_manager = &state_manager;

	// Go To Menu
	state_manager.pushState(std::make_unique<MainMenuState>(&shared_context));
	//state_manager.pushState(std::make_unique<GameOverState>(&shared_context));

	// Create Cursor
	custom_cursor.init();
	window.setMouseCursorVisible(false);

	window.requestFocus();

	return true;
}

void Game::update(float dt)
{
	state_manager.processRequests();
	current_state = state_manager.getCurrentState();


	if (current_state) {
		current_state->update(dt);
	}

	custom_cursor.update(dt);
}

void Game::render() const {
	if (current_state)
		current_state->render(window);


	// UI
	window.setView(window.getDefaultView());

	// Cursor
	window.draw(custom_cursor);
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

// --- PRIVATE ---
// Loaders
void Game::loadTextures() {
	// Load Textures - Titles
	textures.loadTexture("title-background", "title-blur.png");

	// Load Textures - UI
	textures.loadTexture("ui-bar-gradient", "UI/bar-gradient.png");
	textures.loadTexture("ui-health-icon", "UI/health-icon.png");
	textures.loadTexture("ui-oxygen-icon", "UI/oxygen-icon.png");
	textures.loadTexture("ui-hurt-vignette", "UI/hurt-vignette.png");
	textures.loadTexture("ui-vignette", "UI/vignette.png");

	// Load Textures - World
	textures.loadTexture("main-tileset", "kenney_tiny-town/Tilemap/tilemap_packed.png");
	textures.loadTexture("temp-moon-tileset", "World/temp_moon_tileset.png");

	// Load Textures - Player
	textures.loadTexture("player-main", "Player/player_main-blue.png");
	textures.loadTexture("player-shadow", "Player/static_shadow.png");
	textures.loadTexture("player-dead", "Player/player-dead.png");
	textures.loadTexture("bullet", "Player/bullet.png");

	// Load Textures - Enemies
	textures.loadTexture("enemy-alien", "Enemies/alien-enemy.png");

	// Load Texture - Cursor
	textures.loadTexture("cursor-point", "Cursor/pointer_scifi_b.png");
	textures.loadTexture("cursor-not-allowed", "Cursor/disabled.png");
	textures.loadTexture("cursor-pickaxe", "Cursor/tool_pickaxe.png");
	textures.loadTexture("cursor-grab", "Cursor/hand_open.png");

	// Load Texture - Collectables
	textures.loadTexture("collectable-oxygen", "Collectables/oxygen.png");
	textures.loadTexture("collectable-medpack", "Collectables/medpack.png");
	textures.loadTexture("collectable-ammo", "Collectables/ammo.png");
}

void Game::loadFonts() {
	// Load Fonts
	fonts.loadFont("space-age", "space-age/space-age.ttf");
	fonts.loadFont("dream-mma", "dream-mma/dream-mma.ttf");
	fonts.loadFont("space-ranger", "space-ranger/spacerangerexpand.ttf");
}

void Game::loadAudio() {

}

void Game::loadShaders() {
	// Load Shaders
	shaders.loadShader("main-menu-shader", "menu-background.frag", sf::Shader::Fragment);
	shaders.loadShader("pause-shader", "pause-background.frag", sf::Shader::Fragment);
	shaders.loadShader("star-shader", "stars.frag", sf::Shader::Fragment);
}










