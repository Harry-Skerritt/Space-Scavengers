//
// Created by Harry Skerritt on 15/03/2026.
//

#include <iostream>
#include "StateManager.h"


void StateManager::pushState(std::unique_ptr<State> state) {
    m_state_stack.push(std::move(state));
}

void StateManager::popState() {
    if (!m_state_stack.empty()) m_state_stack.pop();
}

State* StateManager::getCurrentState() {
    return m_state_stack.empty() ? nullptr : m_state_stack.top().get();
}

void StateManager::processRequests() {
    if (m_clear_requested) {
        while (!m_state_stack.empty()) {
            m_state_stack.pop();
        }
        m_clear_requested = false;

        std::cout << "[StateManager] Stack Cleared Safely" << std::endl;
    }

    if (m_pending_push) {
        m_state_stack.push(std::move(m_pending_push));
        m_pending_push = nullptr;
    }
}

void StateManager::changeState(std::unique_ptr<State> state) {
    m_clear_requested = true;
    m_pending_push = std::move(state);
}

