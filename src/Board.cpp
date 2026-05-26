#include "Board.hpp"
#include <iostream>
#include <cstdlib> // Yapay zekanın rastgele seçim yapabilmesi için eklendi
#include <ctime>   // Rastgeleliği her oyunda farklı kılmak (zamana bağlamak) için eklendi
#include <algorithm> // Minimax algoritmasındaki std::max ve std::min hesaplamaları için

// YAPICI (Constructor)
Board::Board(const Graphic& graphic) 
    : m_graphic(graphic), 
      m_gridSprite(graphic.getTexture("grid")), 
      m_xSprite(graphic.getTexture("x")),     
      m_oSprite(graphic.getTexture("o")),
      m_backBtn(graphic.getTexture("back_1")), 
      m_gameOverText(graphic.getFont("main_font")) 
{
    // Yapay zeka için rastgele sayı üreticiyi başlat
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    m_xSprite.setScale({2.0f, 2.0f}); 
    m_oSprite.setScale({2.0f, 2.0f});

    // Back butonunu sol üst köşeye yerleştiriyoruz
    m_backBtn.setScale({1.5f, 1.5f});
    m_backPos = {20.f, 20.f};
    m_backBtn.setPosition(m_backPos);

    // Game Over yazısını hazırlıyoruz
    m_gameOverText.setCharacterSize(50);
    m_gameOverText.setFillColor(sf::Color::White);
    m_gameOverText.setOutlineColor(sf::Color::Black);
    m_gameOverText.setOutlineThickness(3.f);

    //matristeki değerleri sıfırlıyor.
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            m_matrix[i][j] = Cell::Empty;
        }
    }
    m_currentPlayer = Cell::X; // Oyuna X başlasın
}

// Herhangi bir oyuncunun kazanıp kazanmadığını kontrol eden fonksiyon
Cell Board::checkWinner() const {
    // Satırları ve sütunları kontrol et
    for (int i = 0; i < 3; ++i) {
        if (m_matrix[i][0] != Cell::Empty && m_matrix[i][0] == m_matrix[i][1] && m_matrix[i][1] == m_matrix[i][2]) return m_matrix[i][0];
        if (m_matrix[0][i] != Cell::Empty && m_matrix[0][i] == m_matrix[1][i] && m_matrix[1][i] == m_matrix[2][i]) return m_matrix[0][i];
    }
    // Çaprazları kontrol et
    if (m_matrix[0][0] != Cell::Empty && m_matrix[0][0] == m_matrix[1][1] && m_matrix[1][1] == m_matrix[2][2]) return m_matrix[0][0];
    if (m_matrix[0][2] != Cell::Empty && m_matrix[0][2] == m_matrix[1][1] && m_matrix[1][1] == m_matrix[2][0]) return m_matrix[0][2];
    
    return Cell::Empty;
}

// Oyun tahtası tamamen doldu mu? (Beraberlik durumu için)
bool Board::isBoardFull() const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (m_matrix[i][j] == Cell::Empty) return false;
        }
    }
    return true;
}

// Normal Mod için Yapay Zeka Mantığı
void Board::makeNormalAIMove() {
    if (isBoardFull()) return;

    // Adım 1 - Eğer oyuncunun (X) kazanacağı bir hamle varsa, araya gir ve o boşluğu doldurarak engelle
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (m_matrix[r][c] == Cell::Empty) {
                m_matrix[r][c] = Cell::X; // X'in oraya oynadığını hayal et (simülasyon)
                if (checkWinner() == Cell::X) {
                    m_matrix[r][c] = Cell::O; // Eğer X kazanıyorsa, hemen O koyarak engelle!
                    m_currentPlayer = Cell::X;
                    return;
                }
                m_matrix[r][c] = Cell::Empty; // Tehlike yoksa hayal etmeyi bırak, eski haline döndür
            }
        }
    }

    // Adım 2 - Eğer engellenecek bir durum yoksa, boş yerlerden rastgele birini seç
    int emptyCount = 0;
    sf::Vector2i emptyCells[9];
    
    // Tahtadaki tüm boş yerleri bir listeye topla
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (m_matrix[r][c] == Cell::Empty) {
                emptyCells[emptyCount] = {r, c};
                emptyCount++;
            }
        }
    }

    // Toplanan boş yerler arasından rastgele birine hamle yap
    if (emptyCount > 0) {
        int randomIndex = std::rand() % emptyCount;
        int r = emptyCells[randomIndex].x;
        int c = emptyCells[randomIndex].y;
        m_matrix[r][c] = Cell::O;
        m_currentPlayer = Cell::X;
    }
}

// İmkansız Mod - Minimax Algoritmasının Beyni (Geleceği Simüle Eder)
int Board::minimax(int depth, bool isMaximizing) {
    Cell winner = checkWinner();
    // Yapay zeka (O) kazanırsa +10 puan, Oyuncu (X) kazanırsa -10 puan ver.
    if (winner == Cell::O) return 10 - depth;
    if (winner == Cell::X) return -10 + depth;
    if (isBoardFull()) return 0; // Beraberlik durumu 0 puan

    if (isMaximizing) {
        int bestScore = -1000;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (m_matrix[r][c] == Cell::Empty) {
                    m_matrix[r][c] = Cell::O; // O hamlesini hayal et
                    int score = minimax(depth + 1, false);
                    m_matrix[r][c] = Cell::Empty; // Hayali geri al
                    bestScore = std::max(score, bestScore);
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (m_matrix[r][c] == Cell::Empty) {
                    m_matrix[r][c] = Cell::X; // X hamlesini hayal et
                    int score = minimax(depth + 1, true);
                    m_matrix[r][c] = Cell::Empty; // Hayali geri al
                    bestScore = std::min(score, bestScore);
                }
            }
        }
        return bestScore;
    }
}

// İmkansız Mod - Yapay zekanın en iyi hamleyi bulup tahtaya oynaması
void Board::makeImpossibleAIMove() {
    if (isBoardFull()) return;

    int bestScore = -1000;
    sf::Vector2i bestMove = {-1, -1};

    // Tüm boş hücreleri tek tek dene ve minimax ile puanlarını hesapla
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (m_matrix[r][c] == Cell::Empty) {
                m_matrix[r][c] = Cell::O; // Hamleyi yap
                int score = minimax(0, false); // Geleceği hesapla
                m_matrix[r][c] = Cell::Empty; // Hamleyi geri al

                if (score > bestScore) {
                    bestScore = score;
                    bestMove = {r, c}; // En yüksek puanlı hamleyi kaydet
                }
            }
        }
    }

    // Bulunan en kusursuz hamleyi tahtaya uygula
    if (bestMove.x != -1) {
        m_matrix[bestMove.x][bestMove.y] = Cell::O;
        m_currentPlayer = Cell::X;
    }
}

// Back butonu için animasyon kontrolü
void Board::updateHover(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    sf::FloatRect backBounds(m_backPos, m_backBtn.getGlobalBounds().size);

    if (backBounds.contains(mouseFloat)) {
        m_backBtn.setTexture(m_graphic.getTexture("back_2")); 
        m_backBtn.setPosition({m_backPos.x, m_backPos.y + 2.f});
    } else {
        m_backBtn.setTexture(m_graphic.getTexture("back_1")); 
        m_backBtn.setPosition(m_backPos);
    }
}

// TIKLAMA MANTIĞI
BoardResult Board::handleInput(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    
    // Önce Back butonuna basılmış mı diye kontrol et
    if (m_backBtn.getGlobalBounds().contains(mouseFloat)) {
        return BoardResult::Back;
    }

    // Oyun bittiyse tıklamaları algılama
    if (m_gameOver) return BoardResult::None;

    //gridde uygun yere tıklamayı ayarlamak için Farenin pozisyonundan ekran boşluğunu ve dış border'ı çıkar.
    int adjustedX = mousePos.x - static_cast<int>(m_gridXeUzaklik) - m_borderKalinlik;
    int adjustedY = mousePos.y - static_cast<int>(m_gridYyeUzaklik) - m_borderKalinlik;

    // Fare dış boşluklara veya dış border'a tıklandıysa iptal et
    if (adjustedX < 0 || adjustedY < 0) return BoardResult::None;

    //Bir hücrenin toplam alanı (Hücre + Sağındaki çizgi) 
    int stepSize = m_cellSize + m_lineKalinlik;

    //Hangi sütun ve satır?
    int col = adjustedX / stepSize;
    int row = adjustedY / stepSize;

    //Çizgilere tıklamayı engelleme
    int modX = adjustedX % stepSize;
    int modY = adjustedY % stepSize;

    if (modX > m_cellSize || modY > m_cellSize) return BoardResult::None;

    if (col >= 0 && col < 3 && row >= 0 && row < 3) {
        // HÜCRE BOŞ MU KONTROLÜ
        if (m_matrix[row][col] == Cell::Empty) {

            // Hamleyi matrise işle
            m_matrix[row][col] = m_currentPlayer;

            // Ghost Mode Mantığı - Sırayı kuyruğa ekle ve gerekirse en eskiyi sil
            if (m_gameMode == SelectedMode::Ghost) {
                if (m_currentPlayer == Cell::X) {
                    m_xMoves.push_back({row, col});
                    if (m_xMoves.size() > 3) {
                        sf::Vector2i oldestX = m_xMoves.front(); 
                        m_matrix[oldestX.x][oldestX.y] = Cell::Empty; 
                        m_xMoves.pop_front(); 
                    }
                } else {
                    m_oMoves.push_back({row, col});
                    if (m_oMoves.size() > 3) {
                        sf::Vector2i oldestO = m_oMoves.front();
                        m_matrix[oldestO.x][oldestO.y] = Cell::Empty;
                        m_oMoves.pop_front();
                    }
                }
            }

            // Sırayı değiştir
            if (m_currentPlayer == Cell::X) {
                m_currentPlayer = Cell::O;
            } 
            else {
                m_currentPlayer = Cell::X;
            }

            std::cout << "Move made. Next player's turn." << std::endl;

            // Yapay Zeka Hamleleri
            if (checkWinner() == Cell::Empty && !isBoardFull()) {
                if (m_gameMode == SelectedMode::Normal && m_currentPlayer == Cell::O) {
                    makeNormalAIMove();
                }
                else if (m_gameMode == SelectedMode::Impossible && m_currentPlayer == Cell::O) {
                    makeImpossibleAIMove();
                }
            }

            // İki tarafın da hamlesi bittikten sonra oyun bitti mi diye kontrol et
            Cell winner = checkWinner();
            // Ghost Mode'da tahta dolmayacağı için isBoardFull kontrolüne gerek yok
            bool boardFull = (m_gameMode == SelectedMode::Ghost) ? false : isBoardFull();

            if (winner != Cell::Empty || boardFull) {
                m_gameOver = true;
                
                // Kazanma yazıları İngilizce yapıldı
                if (winner == Cell::X) m_gameOverText.setString("X WINS!");
                else if (winner == Cell::O) m_gameOverText.setString("O WINS!");
                else m_gameOverText.setString("DRAW!");

                sf::FloatRect textRect = m_gameOverText.getLocalBounds();
                m_gameOverText.setOrigin({textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f});
                m_gameOverText.setPosition({800.f / 2.0f, 100.f}); 
            }
        }
    }

    return BoardResult::None;
}

// Tahtayı sıfırlama fonksiyonu. Oyunu menüye atarken her şeyi ilk haline getirecek.
void Board::reset() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            m_matrix[i][j] = Cell::Empty;
        }
    }
    // Ghost Mode kuyruklarını da temizle
    m_xMoves.clear();
    m_oMoves.clear();

    m_currentPlayer = Cell::X;
    m_gameOver = false;
}

void Board::draw(sf::RenderWindow& window) const {
    window.draw(m_gridSprite);
    
    // Back butonunu çiz
    window.draw(m_backBtn);

    // Eğer oyun bittiyse yazıyı ekrana çiz
    if (m_gameOver) {
        window.draw(m_gameOverText);
    }

    // Ghost Mode - Silinecek en eski taşların koordinatlarını bul
    sf::Vector2i oldestXPos = {-1, -1};
    sf::Vector2i oldestOPos = {-1, -1};
    if (m_gameMode == SelectedMode::Ghost) {
        if (m_xMoves.size() == 3) oldestXPos = m_xMoves.front();
        if (m_oMoves.size() == 3) oldestOPos = m_oMoves.front();
    }

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            
            if (m_matrix[row][col] != Cell::Empty) {
                
                // Hücrenin başlangıç noktalarını senin değişkenlerinle buluyoruz
                float startX = m_gridXeUzaklik + m_borderKalinlik + (col * (m_cellSize + m_lineKalinlik));
                float startY = m_gridYyeUzaklik + m_borderKalinlik + (row * (m_cellSize + m_lineKalinlik));

                if (m_matrix[row][col] == Cell::X) {
                    sf::Sprite tempX = m_xSprite; 
                    
                    // Ghost Mode Saydamlaştırma Mantığı
                    if (m_gameMode == SelectedMode::Ghost && row == oldestXPos.x && col == oldestXPos.y) {
                        tempX.setColor(sf::Color(255, 255, 255, 128)); // %50 saydamlık (Alpha = 128)
                    } else {
                        tempX.setColor(sf::Color(255, 255, 255, 255)); // Tam görünür
                    }

                    float imgWidth = tempX.getGlobalBounds().size.x;
                    float imgHeight = tempX.getGlobalBounds().size.y;
                    
                    float finalX = startX + ((m_cellSize - imgWidth) / 2.0f);
                    float finalY = startY + ((m_cellSize - imgHeight) / 2.0f);

                    tempX.setPosition({finalX, finalY}); 
                    window.draw(tempX); 
                } 
                else if (m_matrix[row][col] == Cell::O) {
                    sf::Sprite tempO = m_oSprite; 

                    // Ghost Mode Saydamlaştırma Mantığı (O taşı için)
                    if (m_gameMode == SelectedMode::Ghost && row == oldestOPos.x && col == oldestOPos.y) {
                        tempO.setColor(sf::Color(255, 255, 255, 128)); // %50 saydamlık
                    } else {
                        tempO.setColor(sf::Color(255, 255, 255, 255)); // Tam görünür
                    }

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

// Maça başlayacak oyuncuyu belirler, eğer yapay zekaysa ilk hamleyi tetikler
void Board::setStartingPlayer(Cell player) {
    m_currentPlayer = player;
    
    // Eğer ilk hamle yapay zekanınsa, direkt ilk hamlesini yaptırıyoruz
    if (m_currentPlayer == Cell::O) {
        if (m_gameMode == SelectedMode::Normal) {
            makeNormalAIMove();
        }
        else if (m_gameMode == SelectedMode::Impossible) {
            makeImpossibleAIMove();
        }
    }
}