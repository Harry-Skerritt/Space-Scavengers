//
// Created by Harry Skerritt on 13/03/2026.
//

#ifndef CAMERA_H
#define CAMERA_H

#include <SFML/Graphics.hpp>

class Camera : sf::View {
    // Funcs
public:
    Camera();
    ~Camera() = default;

    // --- General ---
    sf::View* getCameraView();
    void setNewCameraView(sf::Vector2f size, sf::Vector2f centre);
    void setNewCameraView(float width, float height, float centre_x, float centre_y);


    // --- Zoom ---
    void handleZoom(float mouse_delta);

    // Setters
    void setCameraCanZoom(const bool state) { m_can_zoom = state; }
    void setCameraZoom(float zoom);
    void setCameraMaxZoom(const float max_zoom) { m_max_zoom = max_zoom; }
    void setCameraMinZoom(const float min_zoom) { m_min_zoom = min_zoom; }
    void setCameraZoomRate(const float zoom_rate) { m_zoom_rate = zoom_rate; }

    // Getters
    bool getCanCameraZoom() const { return m_can_zoom; }
    float getCameraZoom() const { return m_current_zoom; }
    float getCameraMaxZoom() const { return m_max_zoom; }
    float getCameraMinZoom() const { return m_min_zoom; }
    float getCameraZoomRate() const { return m_zoom_rate; }

    // --- Movement - Panning ---
    void handlePanning(const sf::RenderWindow* window);

    // Setters
    void setCameraCanPan(const bool state) { m_can_pan = state; }
    void setCameraPanning(const bool state) { m_camera_panning = state; }
    void setLastMousePosition(const sf::Vector2i mouse_pos) { m_last_mouse_pos = mouse_pos; };

    // Getters
    bool getCameraCanPan() const { return m_can_pan; }
    bool getCameraPanning() const { return m_camera_panning; }




// Vars
private:

    // --- Zoom ---
    bool m_can_zoom = true;
    float m_current_zoom = 1.0f;
    float m_max_zoom = 2.0f;
    float m_min_zoom = 0.5f;
    float m_zoom_rate = 0.1f;

    // --- Movement ---
    bool m_can_pan = true;
    bool m_camera_panning = false;
    sf::Vector2i m_last_mouse_pos;
};



#endif //CAMERA_H
