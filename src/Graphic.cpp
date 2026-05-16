#include "Graphic.hpp"
#include <iostream>

Graphic::Graphic() {
    //ilk değer etiket(isim) ikinci değer konumu.
    loadTexture("grid", "assets/Grid.png");
    loadTexture("x", "assets/X.png");
    loadTexture("o", "assets/O.png");

    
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