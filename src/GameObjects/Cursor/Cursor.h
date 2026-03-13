//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef CURSOR_H
#define CURSOR_H

#include <SFML/Graphics.hpp>

#include "../GameObject.h"

enum class CursorState {
    Point,
    NotAllowed
};

class Cursor : public GameObject {
// Funcs
public:
    Cursor(SharedContext* context);

    void init() override;
    void update(float dt) override;

    void setCursorState(CursorState state);


protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    void updateCursorTexture();

// Vars
private:
    CursorState last_cursor_state;

    std::map<CursorState, std::string> cursor_registry;
    float cursor_size = 28;
};



#endif //CURSOR_H
