//
// Created by Harry Skerritt on 19/03/2026.
//

#ifndef ITEMSLOT_H
#define ITEMSLOT_H
#include "../Base/UIElement.h"


class ItemSlot : public UIElement {
// Funcs
public:
    explicit ItemSlot(sf::Vector2f size = { 75.0f, 50.0f });
    sf::FloatRect getGlobalBounds() const override;

    void setSize(sf::Vector2f size);

    void setIconTexture(sf::Texture* texture);

    void setTextSize(const unsigned int size);
    void setTextColour(const sf::Color& colour);
    void setFont(sf::Font* font);

    void setItemAmount(int amount);

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

private:
    void updateLayout();

// Vars
private:
    sf::Vector2f m_size;
    sf::RectangleShape m_background;

    // Icon
    sf::Sprite m_icon;
    sf::Texture* m_texture = nullptr;

    // Text
    sf::Text m_amount_text;
    sf::Font* m_font = nullptr;
    sf::Color m_colour = sf::Color::White;
    unsigned int m_text_size = 20;
    int m_amount = 0;



};



#endif //ITEMSLOT_H
