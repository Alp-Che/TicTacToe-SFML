#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"

// Menüden çıkacak sonuçlar
enum class MenuResult { 
    None,  
    Play, 
    Settings, 
    Exit 
};

class Menu {
public:
    Menu(const Graphic& graphic);
    
    // Tıklamayı algılayıp sonucu döndürecek
    MenuResult handleInput(sf::Vector2i mousePos); 
    
    void draw(sf::RenderWindow& window) const;

private:
    const Graphic& m_graphic;

    // görseller
    sf::Sprite m_logoSprite;
    
    sf::Sprite m_playBtn;
    sf::Sprite m_playBtnClk;

    sf::Sprite m_settingsBtn;
    sf::Sprite m_settingsBtnClk;

    sf::Sprite m_exitBtn;
    sf::Sprite m_exitBtnClk;

    // Butonları ortalamak için ekran boyutu. 
    const float m_screenWidth = 800.f;
};