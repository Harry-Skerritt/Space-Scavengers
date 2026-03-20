//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef NOTIFICATIONFEED_H
#define NOTIFICATIONFEED_H
#pragma once

#include <SFML/Graphics.hpp>


struct Notification {
    sf::Text text;
    sf::Color base_colour;
    float timer;
    float max_life = 3.0f;
    float alpha = 255.0f;
    bool is_dead = false;
};

class NotificationFeed : public sf::Drawable, sf::Transformable {
// Funcs
public:
    NotificationFeed(sf::Font* font);

    void addNotification(const std::string &message, sf::Color colour = sf::Color::White);

    void update(float dt);

protected:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const;

// Vars
private:
    std::vector<Notification> m_notifications;
    sf::Font* m_font;

};



#endif //NOTIFICATIONFEED_H
