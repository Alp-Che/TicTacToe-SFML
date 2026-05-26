#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"
#include "Board.hpp"
#include "Menu.hpp"
#include "ModeMenu.hpp"
#include "SettingsMenu.hpp" // Ayarlar menüsünü dahil ediyoruz

//hangi ekranda kontrollü için
enum class GameState {
    MainMenu,
    ModeMenu,
    TurnMenu, // Sıra seçme ekranı durumu
    SettingsMenu, // Ayarlar ekranı durumu
    Playing
};

class Game {
public:
    Game(); // Pencereyi ve diğer sınıfları başlatacak
    void run(); // Oyun döngüsünü başlatacak ana motor

private:
   
    void processEvents(); // Tıklamaları ve klavyeyi alma
    void update();        // Oyun mantığını günceller 
    void render();        // Ekrana çizim yapar

    sf::RenderWindow m_window; // Oyun penceresi
    
    // Oyunun sahip olduğu temel nesneler
    Graphic m_graphic; 
    Board m_board;     
    Menu m_menu;
    ModeMenu m_modeMenu; 
    SettingsMenu m_settingsMenu; // Ayarlar menüsü nesnesi

    // Sıra seçimi ekranındaki yazılar
    sf::Text m_turnMenuTitle;
    sf::Text m_playerFirstText;
    sf::Text m_aiFirstText;

    // Ayar verilerini hafızada tutacak değişkenler
    int m_currentFPS;
    std::string m_currentLanguage;

    //şu an hangi menüdeyiz?
    GameState m_currentState;

    //şu an hangi moddayız?
    SelectedMode m_currentMode;
};