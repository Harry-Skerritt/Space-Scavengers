//
// Created by Harry Skerritt on 15/03/2026.
//

#ifndef TITLETEXT_H
#define TITLETEXT_H
#include "../UIElement.h"


class TitleText : public UIElement {
// Funcs
public:
    explicit TitleText(sf::Vector2f size = {500.f, 100.0f});

    sf::FloatRect getGlobalBounds() const override;

    void setSize(sf::Vector2f size);
    void setFont(sf::Font* font);
    void setCharacterSize(unsigned int size);
    void setString(const std::string &text);

    void setMainColour(sf::Color colour);
    void setShadowColour(sf::Color colour);
    void setShadowEnabled(const bool state) { m_is_shadow_enabled = state; }
    void setShadowCount(int count);
    void setShadowOffset(sf::Vector2f offset);

protected:
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;

private:
    void setShadowFonts();
    void setShadowCharSize();
    void setShadowColours();
    void setShadowString();
    void setShadowPositions();


// Vars
private:
    sf::RectangleShape m_bound_box;
    sf::Vector2f m_size;

    // Text Vars
    sf::Font* m_font{};
    unsigned int m_character_size = 32;
    std::string m_string = "text";

    sf::Color m_main_colour = sf::Color::White;
    sf::Color m_shadow_colour = sf::Color::Black;
    bool m_is_shadow_enabled = true;
    int m_shadow_count{};
    sf::Vector2f m_shadow_offset = { 3.0f, 3.0f };

    // Text
    sf::Text m_main_text;
    std::vector<sf::Text> m_shadow_texts;

};



#endif //TITLETEXT_H
