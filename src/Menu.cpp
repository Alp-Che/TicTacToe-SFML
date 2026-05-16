#include "Menu.hpp"

Menu::Menu(const Graphic& graphic) 
    : m_graphic(graphic),

      m_logoSprite(graphic.getTexture("logo")),

      m_playBtn(graphic.getTexture("play_button1")),
      m_playBtnClk(graphic.getTexture("play_button2")),

      m_settingsBtn(graphic.getTexture("settings_button1")),
      m_settingsBtnClk(graphic.getTexture("settings_button2")),

      m_exitBtn(graphic.getTexture("exit_button1")),
      m_exitBtnClk(graphic.getTexture("exit_button2"))
{
    // Y ekseninde (yukarıdan aşağıya) yerleşimleri ayarlayalım
    float logoY = 100.f;
    float playY = 350.f;
    float settingsY = 480.f;
    float exitY = 610.f;

    // --- LOGO ORTALAMA VE YERLEŞTİRME ---
    float logoX = (m_screenWidth - m_logoSprite.getGlobalBounds().size.x) / 2.0f;
    m_logoSprite.setPosition({logoX, logoY});

    // --- PLAY BUTONU ---
    float playX = (m_screenWidth - m_playBtn.getGlobalBounds().size.x) / 2.0f;
    m_playBtn.setPosition({playX, playY});

    // --- SETTINGS BUTONU ---
    float settingsX = (m_screenWidth - m_settingsBtn.getGlobalBounds().size.x) / 2.0f;
    m_settingsBtn.setPosition({settingsX, settingsY});

    // --- EXIT BUTONU ---
    float exitX = (m_screenWidth - m_exitBtn.getGlobalBounds().size.x) / 2.0f;
    m_exitBtn.setPosition({exitX, exitY});
}

// TIKLAMA KONTROLÜ
MenuResult Menu::handleInput(sf::Vector2i mousePos) {
    // SFML 3.x contains() fonksiyonu float vektör ister, o yüzden cast ediyoruz
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    // Fare tıklanan nokta Play butonunun sınırları içinde mi?
    if (m_playBtn.getGlobalBounds().contains(mouseFloat)) {
        return MenuResult::Play;
    }
    // Settings butonunda mı?
    if (m_settingsBtn.getGlobalBounds().contains(mouseFloat)) {
        return MenuResult::Settings;
    }
    // Exit butonunda mı?
    if (m_exitBtn.getGlobalBounds().contains(mouseFloat)) {
        return MenuResult::Exit;
    }

    // Hiçbirine tıklanmadıysa None dön
    return MenuResult::None;
}

// ÇİZİM
void Menu::draw(sf::RenderWindow& window) const {
    window.draw(m_logoSprite);
    window.draw(m_playBtn);
    window.draw(m_settingsBtn);
    window.draw(m_exitBtn);
}

