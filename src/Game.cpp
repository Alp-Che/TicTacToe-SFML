#include "Game.hpp"


//YAPICI
Game::Game()
    : m_window(sf::VideoMode({800, 800}), "Tic-Tac-Toe"), // 800x800 pencere
      m_graphic(),          // Kütüphaneciyi oluştur (Resimleri yükler)
      m_board(m_graphic),    // Tahtayı oluştur (Kütüphaneciyi tahtaya bağlar)
      m_menu(m_graphic),            // Menüyü başlat
      m_currentState(GameState::MainMenu)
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

        // Eğer fare hareket edip butonun üstünde durursa
        if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
            if (m_currentState == GameState::MainMenu) {
                m_menu.updateHover(mouseMoved->position);
            }
        }

        // fare tıklanırsa
        if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseButton->button == sf::Mouse::Button::Left) {
                
                // Menüdeysek
                if (m_currentState == GameState::MainMenu) {
                    MenuResult result = m_menu.handleInput(mouseButton->position);
                    
                    if (result == MenuResult::Play) {
                        m_currentState = GameState::Playing; 
                    } 
                    else if (result == MenuResult::Exit) {
                        m_window.close();
                    }
                } 
                // Oyundaysak
                else if (m_currentState == GameState::Playing) {
                    m_board.handleInput(mouseButton->position);
                }
            }
        }
    }
}

//GÜNCELLEME: kimin kazandığı nurdan kontrol edilcek.(üç tane yan yana mı? tarzı sorular)
void Game::update() {
    
}

//ÇİZİM: Her saniye 60 kere ekranı silip baştan çizer
void Game::render() {
    m_window.clear(sf::Color::Black); // Önceki kareyi temizle (Beyaz arka plan)
    
   // Hangi ekrandaysak SADECE onu çizdiriyoruz
    if (m_currentState == GameState::MainMenu) {
        m_menu.draw(m_window);
    } 
    else if (m_currentState == GameState::Playing) {
        m_board.draw(m_window);
    }
    
    m_window.display(); 
}