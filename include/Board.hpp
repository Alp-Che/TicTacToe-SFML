#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"


//hangi modda kontrolü için
enum class SelectedMode {
    None, Normal, Impossible, Ghost, PlayFriend
};

// Hücrelerin alabileceği 3 durumu tanımlıyoruz
enum class Cell { Empty, X, O };

class Board {
public:
    // Yapıcı fonksiyon
    Board(const Graphic& graphic);
    
    // Tıklamayı algılayacak fonksiyon
    void handleInput(sf::Vector2i mousePos); 
    
    // Ekrana çizim yapacak fonksiyon
    void draw(sf::RenderWindow& window) const;

    // YENİ EK: Oyun modunu Board'a bildirmek için eklendi
    void setGameMode(SelectedMode mode) { m_gameMode = mode; }

    // Core Game Logic & AI Setup
    Cell checkWinner() const;
    bool isBoardFull() const;
    void makeNormalAIMove();

private:
    // Graphic sınıfına referans
    const Graphic& m_graphic; 
    
    // Grid görselini tutacak çerçeve (Sprite)
    //X ve O için çerçevelerimiz
    sf::Sprite m_gridSprite;
    sf::Sprite m_xSprite;
    sf::Sprite m_oSprite;
    
    // Sıranın kimde olduğunu tutan değişken 
    Cell m_currentPlayer = Cell::X;
    
    // Arka plandaki 3x3 matrix
    Cell m_matrix[3][3];      

    //Seçilen modu burada saklayacağız
    SelectedMode m_gameMode = SelectedMode::None;

    const float m_gridXeUzaklik = 148.f;  // Ekrandan uzaklık (X)
    const float m_gridYyeUzaklik = 148.f;  // Ekrandan uzaklık (Y)
    const int m_borderKalinlik = 22;       // Dış çerçeve kalınlığı
    const int m_cellSize = 140;         // X ve O alanları
    const int m_lineKalinlik = 20;         // Ara çizgiler
};