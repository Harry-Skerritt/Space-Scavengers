//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef CURSOR_H
#define CURSOR_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../Base/GameObject.h"

enum class CursorState {
    POINT,
    NOT_ALLOWED,
    PICKAXE,
    GRAB,
};

struct CursorConfig {
    std::string texture_name;
    sf::Vector2f offset;
};

class Cursor : public GameObject {
// Funcs
public:
    explicit Cursor(SharedContext* context);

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

    std::map<CursorState, CursorConfig> cursor_registry;
    float cursor_size = 28;
};



#endif //CURSOR_H
