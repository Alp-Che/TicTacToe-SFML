#pragma once                   //birden fazla include edilmesini engelliyor.
#include <SFML/Graphics.hpp>      
#include <map>                 // array ve vektörlere özel isim vermemizi sağlar.(görsellere isim verip her seferinde konumdan çağırmayı engeller)
#include <string>

class Graphic {
public:
    Graphic(); 
    
    //const = görseli değiştirme || &=nesnein kopyasını değil orjinalini al ||  getTexture=dokuyu al fonksiyonu
    //const std::string& name = Fonksiyona hangi resmi istediğimizi söylüyoruz. ||| const=read only
    const sf::Texture& getTexture(const std::string& name) const;

    // YENİ: Fontları almak için fonksiyon
    const sf::Font& getFont(const std::string& name) const;

private:
    // std::map<...>= map kütüphanesini kullan  
    //<std::string, sf::texture>=  ilk değer(string), 2. değer'in(texture) etiketidir. (texture çağırcağın zaman stringi girmen yetecek)
    std::map<std::string, sf::Texture> m_textures;

    //Fontları hafızada tutacak kütüphane
    std::map<std::string, sf::Font> m_fonts;

    //const std::string& name = resme takılcak etiketin ismi    const std::string& filename = adresi
    void loadTexture(const std::string& name, const std::string& filename);

    // Font yükleme fonksiyonu
    void loadFont(const std::string& name, const std::string& filename);
};