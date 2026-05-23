#include "Graphic.hpp"
#include <iostream>

Graphic::Graphic() {
    //ilk değer etiket(isim) ikinci değer konumu.
    loadTexture("grid", "assets/Grid.png");

    loadTexture("x", "assets/X.png");

    loadTexture("o", "assets/O.png");

    

    loadTexture("logo","assets/Logo.png");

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