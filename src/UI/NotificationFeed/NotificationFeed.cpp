//
// Created by Harry Skerritt on 19/03/2026.
//

#include "NotificationFeed.h"

NotificationFeed::NotificationFeed(sf::Font *font) : m_font(font) {}

void NotificationFeed::addNotification(const std::string &message, const sf::Color colour) {
    if (m_notifications.size() > 5) {
        m_notifications.erase(m_notifications.begin());
    }

    Notification notification;
    notification.text.setFont(*m_font);
    notification.text.setString(message);
    notification.text.setCharacterSize(18);
    notification.text.setFillColor(colour);
    notification.timer = notification.max_life;

    m_notifications.push_back(notification);
}

void NotificationFeed::update(float dt) {
    for (auto& notification : m_notifications) {
        notification.timer -= dt;

        if (notification.timer <= 1.0f) {
            notification.alpha = std::max(0.0f, notification.timer * 255.0f);
            notification.text.move(0, -20.0f * dt);

            const sf::Color colour = notification.text.getFillColor();
            notification.text.setFillColor(sf::Color(colour.r, colour.g, colour.b, static_cast<sf::Uint8>(notification.alpha)));

            if (notification.timer <= 0) notification.is_dead = true;
        }

        std::erase_if(m_notifications, [](const Notification& n) { return n.is_dead; });
    }
}

void NotificationFeed::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    const sf::View view = target.getView();
    const sf::Vector2f view_size = view.getSize();
    const sf::Vector2f view_center = view.getCenter();

    const float view_right = view_center.x + (view_size.x / 2.0f);
    const float view_bottom = view_center.y + (view_size.y / 2.0f);

    float y = view_bottom - 40.0f;

    for (int i = m_notifications.size() - 1; i >= 0; --i) {
        sf::RenderStates render_states = sf::RenderStates::Default;

        const float text_width = m_notifications[i].text.getGlobalBounds().width;
        const float x_pos = view_right - text_width - 20.0f;

        render_states.transform.translate(x_pos, y);
        target.draw(m_notifications[i].text, render_states);
        y -= 30.0f;
    }
}



