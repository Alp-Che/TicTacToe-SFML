#pragma once
#include <SFML/Graphics.hpp>
#include "Graphic.hpp"
#include <deque> // Taşların konulma sırasını tutmak için eklendi

// Game.hpp'den buraya taşıdık ki iki sınıf da birbirini tanıyabilsin
//hangi modda kontrolü için
enum class SelectedMode {
    None, Normal, Impossible, Ghost, PlayFriend
};

// Hücrelerin alabileceği 3 durumu tanımlıyoruz
enum class Cell { Empty, X, O };

// Tahta ekranındaki tıklamaların ne anlama geldiğini Game sınıfına iletmek için
enum class BoardResult { None, Back };

class Board {
public:
    // Yapıcı fonksiyon
    Board(const Graphic& graphic);
    
    // Tıklamayı algılayacak fonksiyon
    BoardResult handleInput(sf::Vector2i mousePos); 

    // Back butonu animasyonu için
    void updateHover(sf::Vector2i mousePos);
    
    // Ekrana çizim yapacak fonksiyon
    void draw(sf::RenderWindow& window) const;

    // Oyun modunu Board'a bildirmek için eklendi
    void setGameMode(SelectedMode mode) { m_gameMode = mode; }

    // Oyuna kimin başlayacağını ayarlayan fonksiyon
    void setStartingPlayer(Cell player);

    // Oyun kazanma mantığı ve yapay zeka fonksiyonları
    Cell checkWinner() const;
    bool isBoardFull() const;
    void makeNormalAIMove();
    
    // İmkansız Mod (Minimax) fonksiyonları
    void makeImpossibleAIMove();
    int minimax(int depth, bool isMaximizing);

    // Oyun Döngüsünü tamamlamak için gereken fonksiyonlar
    bool isGameOver() const { return m_gameOver; }
    void reset();

private:
    // Graphic sınıfına referans
    const Graphic& m_graphic; 
    
    // Grid görselini tutacak çerçeve (Sprite)
    //X ve O için çerçevelerimiz
    sf::Sprite m_gridSprite;
    sf::Sprite m_xSprite;
    sf::Sprite m_oSprite;
    
    // Back Butonu ve Game Over yazısı
    sf::Sprite m_backBtn;
    sf::Vector2f m_backPos;
    sf::Text m_gameOverText;

    // Sıranın kimde olduğunu tutan değişken 
    Cell m_currentPlayer = Cell::X;
    
    // Arka plandaki 3x3 matrix
    Cell m_matrix[3][3];      

    // Ghost Mode için taşların koordinat sırasını tutan kuyruklar
    std::deque<sf::Vector2i> m_xMoves;
    std::deque<sf::Vector2i> m_oMoves;

    // Seçilen modu burada saklayacağız
    SelectedMode m_gameMode = SelectedMode::None;

    // Oyun bitti mi durumunu tutan kilit
    bool m_gameOver = false;

    const float m_gridXeUzaklik = 148.f;  // Ekrandan uzaklık (X)
    const float m_gridYyeUzaklik = 148.f;  // Ekrandan uzaklık (Y)
    const int m_borderKalinlik = 22;       // Dış çerçeve kalınlığı
    const int m_cellSize = 140;         // X ve O alanları
    const int m_lineKalinlik = 20;         // Ara çizgiler
};