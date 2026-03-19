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
    float x = 980.0f;
    float y = target.getSize().y - 40.0f;

    for (int i = m_notifications.size() - 1; i >= 0; --i) {
        sf::RenderStates localStates = states;
        localStates.transform.translate(x, y);

        target.draw(m_notifications[i].text, localStates);

        y -= 25.0f;
    }
}



