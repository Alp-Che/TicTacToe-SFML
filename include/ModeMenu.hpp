#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"

// mod çeşitleri
enum class ModeResult { None, Normal, Impossible, Ghost, PlayFriend };

class ModeMenu {
public:
    ModeMenu(const Graphic& graphic);
    ModeResult handleInput(sf::Vector2i mousePos); 
    void updateHover(sf::Vector2i mousePos); 
    void draw(sf::RenderWindow& window) const;

private:
    const Graphic& m_graphic;

    // Mod Butonları
    sf::Sprite m_normalBtn;
    sf::Sprite m_impossibleBtn;
    sf::Sprite m_ghostBtn;
    sf::Sprite m_playFriendBtn;

    // Butonların konumları
    sf::Vector2f m_normalPos;
    sf::Vector2f m_impossiblePos;
    sf::Vector2f m_ghostPos;
    sf::Vector2f m_playFriendPos;

    const float m_screenWidth = 800.f;
};