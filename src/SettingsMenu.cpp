#include "SettingsMenu.hpp"

SettingsMenu::SettingsMenu(const Graphic& graphic)
    : m_graphic(graphic),
      m_backBtn(graphic.getTexture("back_1")),
      m_titleSprite(graphic.getTexture("settings_title")), // Yazı yerine görsel texture'ını alıyoruz (Takma adı Graphic.cpp'de "settings_1.png" olarak ayarlandı kanka)
      m_fpsText(graphic.getFont("main_font")),            // SFML 3 kuralı: Yazıları font ile başlatıyoruz
      m_langText(graphic.getFont("main_font"))
{
    // Geri butonu ayarları
    m_backBtn.setScale({1.5f, 1.5f});
    m_backPos = {20.f, 20.f};
    m_backBtn.setPosition(m_backPos);


    m_titleSprite.setScale({1.f, 1.f}); 
    
    // Görseli ekranın ortasına, eski yazının olduğu yüksekliğe konumlandırmaya devam ediyoruz.
    // (getGlobalBounds() yeni küçültülmüş boyuta göre otomatik hesaplar kanka)
    m_titleSprite.setPosition({(m_screenWidth - m_titleSprite.getGlobalBounds().size.x) / 2.f, 130.f});

    // Seçenek yazılarının boyutları
    m_fpsText.setCharacterSize(35);
    m_fpsText.setFillColor(sf::Color::White);

    m_langText.setCharacterSize(35);
    m_langText.setFillColor(sf::Color::White);

    // Yazıları varsayılan değerlerle ilk kez doldur (İngilizce başlatılıyor)
    updateTexts(60, "EN");
}

void SettingsMenu::updateTexts(int fps, const std::string& lang) {
    m_fpsText.setString("FPS: " + std::to_string(fps));
    m_fpsText.setPosition({(m_screenWidth - m_fpsText.getGlobalBounds().size.x) / 2.f, 350.f});

    m_langText.setString("DIL / LANG: " + lang);
    m_langText.setPosition({(m_screenWidth - m_langText.getGlobalBounds().size.x) / 2.f, 480.f});
}

void SettingsMenu::updateHover(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    // Geri butonunun hover animasyonu
    sf::FloatRect backBounds(m_backPos, m_backBtn.getGlobalBounds().size);
    if (backBounds.contains(mouseFloat)) {
        m_backBtn.setTexture(m_graphic.getTexture("back_2"));
        m_backBtn.setPosition({m_backPos.x, m_backPos.y + 2.f});
    } else {
        m_backBtn.setTexture(m_graphic.getTexture("back_1"));
        m_backBtn.setPosition(m_backPos);
    }

    // FPS yazısının üstüne gelince sarı yapma efekti
    if (m_fpsText.getGlobalBounds().contains(mouseFloat)) {
        m_fpsText.setFillColor(sf::Color::Yellow);
    } else {
        m_fpsText.setFillColor(sf::Color::White);
    }

    // Dil yazısının üstüne gelince sarı yapma efekti
    if (m_langText.getGlobalBounds().contains(mouseFloat)) {
        m_langText.setFillColor(sf::Color::Yellow);
    } else {
        m_langText.setFillColor(sf::Color::White);
    }
}

SettingsResult SettingsMenu::handleInput(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    if (m_backBtn.getGlobalBounds().contains(mouseFloat)) return SettingsResult::Back;
    if (m_fpsText.getGlobalBounds().contains(mouseFloat)) return SettingsResult::ToggleFPS;
    if (m_langText.getGlobalBounds().contains(mouseFloat)) return SettingsResult::ToggleLanguage;

    return SettingsResult::None;
}

void SettingsMenu::draw(sf::RenderWindow& window) const {
    window.draw(m_backBtn);
    
    // Yazı yerine pikselli başlık görselini çiziyoruz
    window.draw(m_titleSprite);
    
    window.draw(m_fpsText);
    window.draw(m_langText);
}