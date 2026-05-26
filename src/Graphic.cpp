#include "Graphic.hpp"
#include <iostream>

Graphic::Graphic() {
    //ilk değer etiket(isim) ikinci değer konumu.
    loadTexture("grid", "assets/Grid.png");

    loadTexture("x", "assets/X.png");

    loadTexture("o", "assets/O.png");

    loadTexture("logo","assets/Logo.png");

    // Ayarlar menüsü için pikselli başlık görseli (assets klasöründe SettingsTitle.png olmalı)
    loadTexture("settings_title", "assets/Settings_1.png");

    loadTexture("exit_button1","assets/Exit_1.png");
    loadTexture("exit_button2","assets/Exit_2.png");
    
    loadTexture("play_button1","assets/Play_1.png");
    loadTexture("play_button2","assets/Play_2.png");

    loadTexture("settings_button1","assets/Settings_1.png");
    loadTexture("settings_button2","assets/Settings_2.png");

    loadTexture("normal_1", "assets/NormalMode_1.png");
    loadTexture("normal_2", "assets/NormalMode_2.png");
    
    loadTexture("impossible_1", "assets/ImpossibleMode_1.png");
    loadTexture("impossible_2", "assets/ImpossibleMode_2.png");
    
    loadTexture("ghost_1", "assets/GhostMode_1.png"); 
    loadTexture("ghost_2", "assets/GhostMode_2.png"); 
    
    loadTexture("playfriend_1", "assets/PlayFriend_1.png");
    loadTexture("playfriend_2", "assets/PlayFriend_2.png");

    // Back butonu kaplamaları
    loadTexture("back_1", "assets/Back_1.png");
    loadTexture("back_2", "assets/Back_2.png");

    // Game Over yazısı için font (klasöründe font.ttf olmalı)
    loadFont("main_font", "assets/font.ttf");
}

//grafikler doğru çekilmezse hata mesajı verdirten fonksiyon.
void Graphic::loadTexture(const std::string& name, const std::string& filename) {
    sf::Texture tex; //texture veri tipini saklicak tex diye bir değişken olışur.
    
    //eğer dosya düzgünce yüklenirse  std::move(tex) = görseli tex değişkene taşı, yüklenmezse hata mesajı ver. 
    if (tex.loadFromFile(filename)) {
        m_textures[name] = std::move(tex);
    } else {
        std::cerr << "Hata: " << filename << " yuklenemedi!" << std::endl;
    }
}

// Fontları güvenli şekilde yükleyen fonksiyon (SFML 3 için openFromFile kullanıldı)
void Graphic::loadFont(const std::string& name, const std::string& filename) {
    sf::Font font;
    if (font.openFromFile(filename)) {
        m_fonts[name] = std::move(font);
    } else {
        std::cerr << "Hata: " << filename << " yuklenemedi!" << std::endl;
    }
}

const sf::Texture& Graphic::getTexture(const std::string& name) const {
    try {
        return m_textures.at(name); 
    } catch (const std::out_of_range& e) {
        std::cerr << "Hata: Texture bulunamadi -> " << name << std::endl;
        // Burada programı durdurabilir veya boş bir referans dönebilirsin
        static sf::Texture empty;
        return empty;
    }
}

// Fontu diğer sınıflara dağıtan fonksiyon
const sf::Font& Graphic::getFont(const std::string& name) const {
    try {
        return m_fonts.at(name);
    } catch (const std::out_of_range& e) {
        std::cerr << "Hata: Font bulunamadi -> " << name << std::endl;
        static sf::Font empty;
        return empty;
    }
}