#include "Board.hpp"
#include <iostream>


// YAPICI (Constructor)
Board::Board(const Graphic& graphic) 
    : m_graphic(graphic), 
      m_gridSprite(graphic.getTexture("grid")), 
      m_xSprite(graphic.getTexture("x")),     
      m_oSprite(graphic.getTexture("o"))

      
{

    m_xSprite.setScale({2.0f, 2.0f}); 
    m_oSprite.setScale({2.0f, 2.0f});

    //matristeki değerleri sıfırlıyor.
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            m_matrix[i][j] = Cell::Empty;
        }
    }
    m_currentPlayer = Cell::X; // Oyuna X başlasın
}

// TIKLAMA MANTIĞI
void Board::handleInput(sf::Vector2i mousePos) {
    //gridde uygun yere tıklamayı ayarlamak için Farenin pozisyonundan ekran boşluğunu ve dış border'ı çıkar.
    int adjustedX = mousePos.x - static_cast<int>(m_gridXeUzaklik) - m_borderKalinlik;
    int adjustedY = mousePos.y - static_cast<int>(m_gridYyeUzaklik) - m_borderKalinlik;

    // Fare dış boşluklara veya dış border'a tıklandıysa iptal et
    if (adjustedX < 0 || adjustedY < 0) return;

    //Bir hücrenin toplam alanı (Hücre + Sağındaki çizgi) 
    int stepSize = m_cellSize + m_lineKalinlik;

    //Hangi sütun ve satır?
    int col = adjustedX / stepSize;
    int row = adjustedY / stepSize;

    //Çizgilere tıklamayı engelleme
    int modX = adjustedX % stepSize;
    int modY = adjustedY % stepSize;

    if (col >= 0 && col < 3 && row >= 0 && row < 3) {
        // HÜCRE BOŞ MU KONTROLÜ
        if (m_matrix[row][col] == Cell::Empty) {

            // Hamleyi matrise işle
            m_matrix[row][col] = m_currentPlayer;

            // Sırayı değiştir
            if (m_currentPlayer == Cell::X) {
                m_currentPlayer = Cell::O;
            } 
            else {
                m_currentPlayer = Cell::X;
            }

        std::cout << "Hamle yapildi. Sira diger oyuncuda." << std::endl;
        }
    }

}

void Board::draw(sf::RenderWindow& window) const {
    window.draw(m_gridSprite);

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            
            if (m_matrix[row][col] != Cell::Empty) {
                
                // Hücrenin başlangıç noktalarını senin değişkenlerinle buluyoruz
                float startX = m_gridXeUzaklik + m_borderKalinlik + (col * (m_cellSize + m_lineKalinlik));
                float startY = m_gridYyeUzaklik + m_borderKalinlik + (row * (m_cellSize + m_lineKalinlik));

                if (m_matrix[row][col] == Cell::X) {
                    sf::Sprite tempX = m_xSprite; 
                    
                    float imgWidth = tempX.getGlobalBounds().size.x;
                    float imgHeight = tempX.getGlobalBounds().size.y;
                    
                    float finalX = startX + ((m_cellSize - imgWidth) / 2.0f);
                    float finalY = startY + ((m_cellSize - imgHeight) / 2.0f);

                    tempX.setPosition({finalX, finalY}); 
                    window.draw(tempX); 
                } 
                else if (m_matrix[row][col] == Cell::O) {
                    sf::Sprite tempO = m_oSprite; 
                    
                    float imgWidth = tempO.getGlobalBounds().size.x;
                    float imgHeight = tempO.getGlobalBounds().size.y;
                    
                    float finalX = startX + ((m_cellSize - imgWidth) / 2.0f);
                    float finalY = startY + ((m_cellSize - imgHeight) / 2.0f);

                    tempO.setPosition({finalX, finalY}); 
                    window.draw(tempO); 
                }
            }
        }
    }
}