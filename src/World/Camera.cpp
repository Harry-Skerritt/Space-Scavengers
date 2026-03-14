//
// Created by Harry Skerritt on 13/03/2026.
//

#include "Camera.h"

#include <iostream>

Camera::Camera() {}


// --- General ---
sf::View* Camera::getCameraView() {
    return this;
}

void Camera::setNewCameraView(const sf::Vector2f size, const sf::Vector2f centre) {
    this->setSize(size);
    this->setCenter(centre);
}

void Camera::setNewCameraView(float width, float height, float centre_x, float centre_y) {
    setNewCameraView({ width, height }, { centre_x, centre_y });
}


void Camera::updateMovement(const sf::RenderWindow* window) {
    if (m_camera_mode == CameraMode::Panning) {
        handlePanning(window);
    } else if (m_camera_mode == CameraMode::Following) {
        handleFollowing();
    }
}

// --- Zoom ---
void Camera::setCameraZoom(const float zoom) {
    this->zoom(zoom);
    m_current_zoom = zoom;
}

void Camera::handleZoom(const float mouse_delta) {
    if (m_camera_mode == CameraMode::Static) return;

    const float zoom_factor = (mouse_delta > 0) ? (1.0f - m_zoom_rate) : (1.0f + m_zoom_rate);
    float projected_zoom = m_current_zoom * zoom_factor;

    if (projected_zoom >= m_min_zoom && projected_zoom <= m_max_zoom) {
        this->zoom(zoom_factor);
        m_current_zoom = projected_zoom;
    }
}

// --- Movement - Panning ---
void Camera::handlePanning(const sf::RenderWindow* window) {
    if (m_camera_mode != CameraMode::Panning) return;

    if (m_camera_panning) {
        const sf::Vector2i current_mouse_pos = sf::Mouse::getPosition(*window);
        const sf::Vector2f delta = window->mapPixelToCoords(m_last_mouse_pos, *this) -
                             window->mapPixelToCoords(current_mouse_pos, *this);

        this->move(delta);
        m_last_mouse_pos = current_mouse_pos;
    }
}

// --- Movement - Following ---
void Camera::setFollowTarget(GameObject *target) {
    m_follow_target = target;
    this->setCenter(m_follow_target->getPosition());
}

void Camera::handleFollowing() {
    if (m_follow_target == nullptr) {
        std::cerr << "[Camera] Follow Target is null" << std::endl;
        return;
    }

    sf::Vector2f pos = m_follow_target->getSpritePos();
    this->setCenter(pos);
}









