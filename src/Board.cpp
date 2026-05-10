#include "Board.hpp"
#include <iostream>

// YAPICI (Constructor)
Board::Board(const Graphic& graphic) 
    : m_graphic(graphic), 
      m_gridSprite(graphic.getTexture("grid")) 
{

    //matristeki değerleri sıfırlıyor.
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            m_matrix[i][j] = Cell::Empty;
        }
    }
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

    //Eğer fare griddeki(x-o-x) alanın pikselini geçtiyse iptal et
    if (modX > m_cellSize || modY > m_cellSize) return;

    //Her şey doğruysa ve tahtanın sınırları içindeysek işlemi yap
    if (col >= 0 && col < 3 && row >= 0 && row < 3) {
        if (m_matrix[row][col] == Cell::Empty) {
            std::cout << "Tiklanan Hucre: Satir " << row << ", Sutun " << col << std::endl;
            m_matrix[row][col] = Cell::X;
        }
    }
}

void Board::draw(sf::RenderWindow& window) const {
    window.draw(m_gridSprite);
}