#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"

enum class MenuResult { None, Play, Settings, Exit };

class Menu {
public:
    Menu(const Graphic& graphic);
    MenuResult handleInput(sf::Vector2i mousePos); 
    void updateHover(sf::Vector2i mousePos); 
    void draw(sf::RenderWindow& window) const;

private:
    const Graphic& m_graphic;

    sf::Sprite m_logoSprite;
    sf::Sprite m_playBtn;      
    sf::Sprite m_settingsBtn;  
    sf::Sprite m_exitBtn;      

    sf::Vector2f m_playPos;
    sf::Vector2f m_settingsPos;
    sf::Vector2f m_exitPos;

    const float m_screenWidth = 800.f;
};