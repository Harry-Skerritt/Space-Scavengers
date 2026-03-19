//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef CAMERA_H
#define CAMERA_H
#pragma once

#include <SFML/Graphics.hpp>

#include "../GameObjects/Base/GameObject.h"

enum class CameraMode {
    PANNING,            // Player can pan AND zoom
    FOLLOWING,          // Cam follows target AND Player can zoom
    ZOOM_ONLY,          // Player can only zoom
    STATIC              // Player has no control
};

class Camera : public sf::View {
// Funcs
public:
    Camera();
    ~Camera() = default;

    // --- General ---
    sf::View* getCameraView();
    void setNewCameraView(sf::Vector2f size, sf::Vector2f centre);
    void setNewCameraView(float width, float height, float centre_x, float centre_y);

    void setCameraMode(const CameraMode mode) { m_camera_mode = mode; }
    CameraMode getCameraMode() const { return m_camera_mode; }

    void updateMovement(const sf::RenderWindow* window);

    // --- Zoom ---
    void handleZoom(float mouse_delta);

    // Setters
    void setCameraZoom(float zoom);
    void setCameraMaxZoom(const float max_zoom) { m_max_zoom = max_zoom; }
    void setCameraMinZoom(const float min_zoom) { m_min_zoom = min_zoom; }
    void setCameraZoomRate(const float zoom_rate) { m_zoom_rate = zoom_rate; }
    void setSpecialZoom(const bool state) { m_special_zoom = state; }

    // Getters
    float getCameraZoom() const { return m_current_zoom; }
    float getCameraMaxZoom() const { return m_max_zoom; }
    float getCameraMinZoom() const { return m_min_zoom; }
    float getCameraZoomRate() const { return m_zoom_rate; }

    // --- Movement - Panning ---
    // Setters
    void setCameraPanning(const bool state) { m_camera_panning = state; }
    void setLastMousePosition(const sf::Vector2i mouse_pos) { m_last_mouse_pos = mouse_pos; };

    // Getters
    bool getCameraPanning() const { return m_camera_panning; }

    // --- Movement - Following ---
    void setFollowTarget(GameObject* target);


private:
    // --- Movement - Panning ---
    void handlePanning(const sf::RenderWindow* window);

    // --- Movement - Following ---
    void handleFollowing();

// Vars
private:

    CameraMode m_camera_mode = CameraMode::PANNING;

    // --- Zoom ---
    float m_current_zoom = 1.0f;
    float m_max_zoom = 2.0f;
    float m_min_zoom = 0.5f;
    float m_zoom_rate = 0.1f;
    bool m_special_zoom = false;

    // --- Movement - Panning ---
    bool m_camera_panning = false;
    sf::Vector2i m_last_mouse_pos;

    // --- Camera Following ---
    GameObject* m_follow_target = nullptr;
};



#endif //CAMERA_H
