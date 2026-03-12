//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <SFML/Graphics.hpp>

#include "../../GameObjects/Player/Player.h"

#include "../../Managers/StateManager/State.h"
#include "../../Managers/SharedContext.h"

#include "../../World/Tilemap/TileMap.h"
#include "../../World/Tileset/Tileset.h"
#include "../../World/Procedural/ProceduralGenerator.h"

#include "../../Types.h"


class GameState : public State {

// Funcs
public:
    explicit GameState(SharedContext* context);
    void update(float dt) override;
    void render(sf::RenderWindow &window) override;

    // Events
    void handleKey(sf::Keyboard::Key key, float dt) override;
    void handleMouseButtons(const sf::Event& event) override;
    void handleMouseMove(int x, int y) override;
    void handleMouseScrolled(float delta) override;
    void handleResize(float width, float height) override;

// Vars
private:
    SharedContext* m_context;

    // Player
    Player player;

    // World & Tile Map
    TileMap tilemap;
    Tileset main_tileset;
    ProceduralGenerator generator;

    // Camera
    sf::View m_camera;
    float m_camera_zoom = 1.0f;
    const float MAX_ZOOM = 6.0f;
    const float MIN_ZOOM = 0.9f;
    sf::Vector2i last_hovered_tile = {-1, -1};
    bool is_camera_panning = false;
    sf::Vector2i last_mouse_pos;

};



#endif //GAMESTATE_H
