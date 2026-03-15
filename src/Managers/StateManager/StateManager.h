//
// Created by Harry Skerritt on 27/02/2026.
//

#ifndef STATEMANAGER_H
#define STATEMANAGER_H
#pragma once

#include <memory>
#include <stack>

#include "State.h"

class StateManager {
public:
    void pushState(std::unique_ptr<State> state);

    void popState();

    State* getCurrentState();

    void processRequests();

    // Hard clear
    void requestClear() { m_clear_requested = true; }

    // Soft Clear - Clear then Push
    void changeState(std::unique_ptr<State> state);



// Vars
private:
    std::stack<std::unique_ptr<State>> m_state_stack;

    std::unique_ptr<State> m_pending_push = nullptr;
    bool m_clear_requested = false;
};



#endif //STATEMANAGER_H
