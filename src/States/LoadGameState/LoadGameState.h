//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef LOADGAMESTATE_H
#define LOADGAMESTATE_H

#include <SFML/Graphics.hpp>

#include "../../Managers/SharedContext.h"
#include "../../Managers/StateManager/State.h"
#include "../../World/Camera.h"

class LoadGameState : public State {

// Funcs
public:
    explicit  LoadGameState(SharedContext* context);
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
    Camera m_camera;
};



#endif //LOADGAMESTATE_H
