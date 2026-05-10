#include "Game.hpp"

//YAPICI
Game::Game()
    : m_window(sf::VideoMode({800, 800}), "Tic-Tac-Toe"), // 800x800 pencere
      m_graphic(),          // Kütüphaneciyi oluştur (Resimleri yükler)
      m_board(m_graphic)    // Tahtayı oluştur (Kütüphaneciyi tahtaya bağlar)
{
    //60 fps ile dosyayı çalıştır
    m_window.setFramerateLimit(60);
}

//ANA MOTOR: Oyun açık kaldığı sürece bu döngü döner
void Game::run() {
    while (m_window.isOpen()) {
        processEvents(); // Tıklandı mı diye bak
        update();        // Mantığı güncelle
        render();        // Ekrana çiz
    }
}

//GİRDİ KONTROLÜ: Mouse ve Klavye hareketlerini yakalar
void Game::processEvents() {
    

    while (const std::optional event = m_window.pollEvent()) {
        
        // Çarpı tuşuna basılırsa pencereyi kapat
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        // Eğer mouse'a tıklandıysa
        if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseButton->button == sf::Mouse::Button::Left) {
                // Tıklanan piksel koordinatını Boardda işaretle
                m_board.handleInput(mouseButton->position);
            }
        }
    }
}

//GÜNCELLEME: kimin kazandığı nurdan kontrol edilcek.(üç tane yan yana mı? tarzı sorular)
void Game::update() {
    
}

// 5. ÇİZİM: Her saniye 60 kere ekranı silip baştan çizer
void Game::render() {
    m_window.clear(sf::Color::Black); // Önceki kareyi temizle (Beyaz arka plan)
    
    m_board.draw(m_window); // Tahtayı çizdir
    
    m_window.display(); // Çizilenleri ekrana yansıt
}