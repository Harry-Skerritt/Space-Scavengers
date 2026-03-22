
#ifndef PLATFORMER_GAME_H
#define PLATFORMER_GAME_H
#pragma once

#include <SFML/Graphics.hpp>

#include "GameObjects/Cursor/Cursor.h"
#include "Managers/SharedContext.h"
#include "Managers/EnemyManager/EnemyManager.h"
#include "Managers/StateManager/StateManager.h"
#include "Managers/TextureManager/TextureManager.h"
#include "Managers/CollectableManager/CollectableManager.h"
#include "Managers/AudioManager/AudioManager.h"

class Game
{
// Funcs
public:
	explicit Game(sf::RenderWindow& window);
	~Game();
	bool init();
	void update(float dt);
	void render() const;

	void handleResize(float width, float height) const;

	void handleKey(sf::Keyboard::Key key, float dt) const;
	void handleMouseButtons(const sf::Event& event) const;
	void handleMouseMove(int x, int y) const;
	void handleMouseScrolled(float delta) const;

private:
	// Loaders
	void loadTextures();
	void loadFonts();
	void loadAudio();
	void loadShaders();

// Vars
private:
	sf::RenderWindow& window;

	StateManager state_manager;
	TextureManager textures;
	FontManager fonts;
	ShaderManager shaders;
	EnemyManager enemies;
	CollectableManager collectables;
	AudioManager audio;

	SharedContext shared_context;

	State* current_state = nullptr;

	static constexpr int WORLD_SIZE = 150;

	Cursor custom_cursor;

};

#endif // PLATFORMER_GAME_H
