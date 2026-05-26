#include "Game.hpp"

//YAPICI
Game::Game()
    : m_window(sf::VideoMode({800, 800}), "Tic-Tac-Toe"), // 800x800 pencere
      m_graphic(),          // Kütüphaneciyi oluştur (Resimleri yükler)
      m_board(m_graphic),    // Tahtayı oluştur (Kütüphaneciyi tahtaya bağlar)
      m_menu(m_graphic),            // Menüyü başlat
      m_modeMenu(m_graphic),        // Modu başlat
      m_settingsMenu(m_graphic),    // Ayarlar menüsünü başlat
      m_turnMenuTitle(m_graphic.getFont("main_font")),   // SFML 3 kuralları, yazıları fontla başlat
      m_playerFirstText(m_graphic.getFont("main_font")), // SFML 3 kuralları
      m_aiFirstText(m_graphic.getFont("main_font")),     // SFML 3 kuralları
      m_currentFPS(60),             // Varsayılan FPS değeri
      m_currentLanguage("EN"),      // Varsayılan Dil değeri EN (İngilizce) yapıldı
      m_currentState(GameState::MainMenu),
      m_currentMode(SelectedMode::None)
{
    // Sıra seçimi menüsü yazılarının hazırlanması (İngilizceye çevrildi)
    m_turnMenuTitle.setString("WHO WILL START?");
    m_turnMenuTitle.setCharacterSize(50);
    m_turnMenuTitle.setFillColor(sf::Color::White);
    m_turnMenuTitle.setPosition({(800.f - m_turnMenuTitle.getGlobalBounds().size.x) / 2.f, 200.f});

    m_playerFirstText.setString("1. PLAYER (X)");
    m_playerFirstText.setCharacterSize(35);
    m_playerFirstText.setFillColor(sf::Color::Green);
    m_playerFirstText.setPosition({(800.f - m_playerFirstText.getGlobalBounds().size.x) / 2.f, 400.f});

    m_aiFirstText.setString("2. AI (O)");
    m_aiFirstText.setCharacterSize(35);
    m_aiFirstText.setFillColor(sf::Color::Red);
    m_aiFirstText.setPosition({(800.f - m_aiFirstText.getGlobalBounds().size.x) / 2.f, 500.f});

    //60 fps ile dosyayı çalıştır
    m_window.setFramerateLimit(m_currentFPS);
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
            // Ayarlar ekranındayken fare hareketini bildir
            else if (m_currentState == GameState::SettingsMenu) {
                m_settingsMenu.updateHover(mouseMoved->position);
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
                    // Settings butonuna basınca ayarlar ekranına git
                    else if (result == MenuResult::Settings) {
                        m_currentState = GameState::SettingsMenu;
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

                        // Eğer arkadaşla oynuyorsak VEYA Ghost moddaysak direkt başla, yapay zekaysa (Normal/Impossible) önce sıra seçme ekranına git
                        if (m_currentMode == SelectedMode::PlayFriend || m_currentMode == SelectedMode::Ghost) {
                            m_board.setStartingPlayer(Cell::X);
                            m_currentState = GameState::Playing;
                        } else {
                            m_currentState = GameState::TurnMenu; // Sıra seçme ekranına yönlendir
                        }
                    }
                }
                // Ayarlar ekranında tıklama kontrolleri
                else if (m_currentState == GameState::SettingsMenu) {
                    SettingsResult result = m_settingsMenu.handleInput(mouseButton->position);
                    if (result == SettingsResult::Back) {
                        m_currentState = GameState::MainMenu; // Geri butonuna basınca ana menüye dön
                    }
                    else if (result == SettingsResult::ToggleFPS) {
                        m_currentFPS = (m_currentFPS == 60) ? 30 : 60; // FPS'i değiştir
                        m_window.setFramerateLimit(m_currentFPS);      // Motor limitini güncelle
                        m_settingsMenu.updateTexts(m_currentFPS, m_currentLanguage);
                    }
                    else if (result == SettingsResult::ToggleLanguage) {
                        m_currentLanguage = (m_currentLanguage == "TR") ? "EN" : "TR"; // Dili değiştir
                        m_settingsMenu.updateTexts(m_currentFPS, m_currentLanguage);
                    }
                }
                // Sıra seçme ekranında tıklama kontrolü
                else if (m_currentState == GameState::TurnMenu) {
                    sf::Vector2f mouseFloat(static_cast<float>(mouseButton->position.x), static_cast<float>(mouseButton->position.y));
                    
                    // Oyuncu başlasın seçeneği
                    if (m_playerFirstText.getGlobalBounds().contains(mouseFloat)) {
                        m_board.setStartingPlayer(Cell::X); // Oyuncu X olarak başlar
                        m_currentState = GameState::Playing;
                    }
                    // Yapay zeka başlasın seçeneği
                    else if (m_aiFirstText.getGlobalBounds().contains(mouseFloat)) {
                        m_board.setStartingPlayer(Cell::O); // AI O olarak başlar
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
                        // Oyun devam ediyorsa, tıklama sonucunu al. Geri butonuna basıldıysa menüye dön.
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
    // Ayarlar ekranını çizdir
    else if (m_currentState == GameState::SettingsMenu) {
        m_settingsMenu.draw(m_window);
    }
    else if (m_currentState == GameState::TurnMenu) {
        m_window.draw(m_turnMenuTitle);
        m_window.draw(m_playerFirstText);
        m_window.draw(m_aiFirstText);
    }
    else if (m_currentState == GameState::Playing) {
        m_board.draw(m_window);
    }
    
    m_window.display(); 
}