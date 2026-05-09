#include <SFML/Graphics.hpp>
#include <optional> // std::optional için gerekli

int main() {
    // SFML 3.0'da VideoMode artık süslü parantez {} ile ilklendirilir
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML 3.0 Modern Yapı");
    window.setFramerateLimit(60);

    sf::CircleShape player(50.f);
    player.setFillColor(sf::Color::Green);
    player.setPosition({375.f, 275.f});

    // Ana Döngü
    while (window.isOpen()) {
        
        // DOĞRU EVENT YAPISI: 
        // SFML 3'te pollEvent() parametre almaz, std::optional döndürür.
        while (const std::optional event = window.pollEvent()) {
            
            // Etkinlik tipini kontrol etmenin modern yolu:
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // Girdi Kontrolü (Geleneksel yöntem hala geçerli)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape)) {
            window.close();
        }

        // Çizim İşlemleri
        window.clear(sf::Color::Black);
        window.draw(player);
        window.display();
    }

    return 0;
}