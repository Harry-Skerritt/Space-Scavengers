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
    void pushState(std::unique_ptr<State> state) {
        m_state_stack.push(std::move(state));
    }

    void popState() {
        if (!m_state_stack.empty()) m_state_stack.pop();
    }

    State* getCurrentState() {
        return m_state_stack.empty() ? nullptr : m_state_stack.top().get();
    }

// Vars
private:
    std::stack<std::unique_ptr<State>> m_state_stack;
};



#endif //STATEMANAGER_H
