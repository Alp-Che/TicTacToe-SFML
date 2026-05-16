#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"
#include "Board.hpp"
#include "Menu.hpp"

enum class GameState {
    MainMenu,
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

    //şu an hangi menüdeyiz?
    GameState m_currentState;
};