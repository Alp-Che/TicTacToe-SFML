#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"

// Ayarlar menüsünden dönecek tıklama sonuçları
enum class SettingsResult { None, Back, ToggleFPS, ToggleLanguage };

class SettingsMenu {
public:
    SettingsMenu(const Graphic& graphic);
    SettingsResult handleInput(sf::Vector2i mousePos);
    void updateHover(sf::Vector2i mousePos);
    void draw(sf::RenderWindow& window) const;

    // Değişen ayarlara göre ekrandaki metinleri dinamik güncellemek için
    void updateTexts(int fps, const std::string& lang);

private:
    const Graphic& m_graphic;

    // Geri butonu ve konum değişkenleri
    sf::Sprite m_backBtn;
    sf::Vector2f m_backPos;

    // Yazı yerine pikselli başlık görseli (Sprite) kullanıyoruz
    sf::Sprite m_titleSprite;

    // Ayarlar menüsü seçenek metinleri
    sf::Text m_fpsText;
    sf::Text m_langText;

    const float m_screenWidth = 800.f;
};