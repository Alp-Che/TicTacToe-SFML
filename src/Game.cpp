#include "Game.hpp"

//YAPICI
Game::Game()
    : m_window(sf::VideoMode({800, 800}), "Tic-Tac-Toe"), // 800x800 pencere
      m_graphic(),          // Kütüphaneciyi oluştur (Resimleri yükler)
      m_board(m_graphic),    // Tahtayı oluştur (Kütüphaneciyi tahtaya bağlar)
      m_menu(m_graphic),            // Menüyü başlat
      m_modeMenu(m_graphic),        // Modu başlat
      m_currentState(GameState::MainMenu),
      m_currentMode(SelectedMode::None)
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
            // Oyun ModeMenu ekranındayken de fare hareketini menüye bildir
            else if (m_currentState == GameState::ModeMenu) {
                m_modeMenu.updateHover(mouseMoved->position);
            }
            // Oyun içindeyken Back butonunun animasyonu için
            else if (m_currentState == GameState::Playing) {
                m_board.updateHover(mouseMoved->position);
            }
        }

        // fare tıklanırsa
        if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseButton->button == sf::Mouse::Button::Left) {
                
                // Ana menüdeysek
                if (m_currentState == GameState::MainMenu) {
                    MenuResult result = m_menu.handleInput(mouseButton->position);
                    
                    if (result == MenuResult::Play) {
                        m_currentState = GameState::ModeMenu; // Play'e basınca mod seçimine git
                    } 
                    else if (result == MenuResult::Exit) {
                        m_window.close();
                    }
                } 
                //Mod menüsündeysek
                else if (m_currentState == GameState::ModeMenu) {
                    ModeResult result = m_modeMenu.handleInput(mouseButton->position);
                    
                    if (result != ModeResult::None) {
                        
                        // Seçilen modu hafızaya al
                        if (result == ModeResult::Normal) m_currentMode = SelectedMode::Normal;
                        if (result == ModeResult::Impossible) m_currentMode = SelectedMode::Impossible;
                        if (result == ModeResult::Ghost) m_currentMode = SelectedMode::Ghost;
                        if (result == ModeResult::PlayFriend) m_currentMode = SelectedMode::PlayFriend;
                        
                        // Seçtiğin modu tahtaya (Board) bildiriyoruz ki yapay zeka uyanıp devreye girsin!
                        m_board.setGameMode(m_currentMode);

                        // Oyuna geçiş yap
                        m_currentState = GameState::Playing;
                    }
                }
                // --- OYUNDAYSAK ---
                else if (m_currentState == GameState::Playing) {
                    // Oyun bittiyse (biri kazandıysa veya berabereyse), ekrana tıklandığında tahtayı sıfırla ve menüye dön
                    if (m_board.isGameOver()) {
                        m_board.reset();
                        m_currentState = GameState::ModeMenu;
                    } else {
                        // YENİ: Oyun devam ediyorsa, tıklama sonucunu al. Geri butonuna basıldıysa menüye dön.
                        BoardResult result = m_board.handleInput(mouseButton->position);
                        if (result == BoardResult::Back) {
                            m_board.reset(); // Geri çıkarken tahtayı da sıfırla
                            m_currentState = GameState::ModeMenu;
                        }
                    }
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
    else if (m_currentState == GameState::ModeMenu) {
        m_modeMenu.draw(m_window); // Mod butonlarını ekrana basan satır
    }
    else if (m_currentState == GameState::Playing) {
        m_board.draw(m_window);
    }
    
    m_window.display(); 
}