#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"
#include "Board.hpp"
#include "Menu.hpp"
#include "ModeMenu.hpp"

//hangi ekranda kontrollü için
enum class GameState {
    MainMenu,
    ModeMenu,
    TurnMenu, // Sıra seçme ekranı durumu
    Playing
};

// NOT: SelectedMode'u buradan sildik çünkü zaten Board.hpp içinde tanımlı! Çift tanımlama hatası kalktı.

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

    // Sıra seçimi ekranındaki yazılar
    sf::Text m_turnMenuTitle;
    sf::Text m_playerFirstText;
    sf::Text m_aiFirstText;

    //şu an hangi menüdeyiz?
    GameState m_currentState;

    //şu an hangi moddayız?
    SelectedMode m_currentMode;
};