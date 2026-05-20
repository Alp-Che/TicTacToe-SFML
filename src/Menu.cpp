#include "Menu.hpp"

Menu::Menu(const Graphic& graphic) 
    : m_graphic(graphic),
      m_logoSprite(graphic.getTexture("logo")),
      m_playBtn(graphic.getTexture("play_button1")),         // İlk resmi koy
      m_settingsBtn(graphic.getTexture("settings_button1")), // İlk resmi koy
      m_exitBtn(graphic.getTexture("exit_button1"))          // İlk resmi koy
{
    float logoY = 100.f;
    float logoX = (m_screenWidth - m_logoSprite.getGlobalBounds().size.x) / 2.0f;
    m_logoSprite.setPosition({logoX, logoY});

    m_playPos.y = 350.f;
    m_playPos.x = (m_screenWidth - m_playBtn.getGlobalBounds().size.x) / 2.0f;
    m_playBtn.setPosition(m_playPos);

    m_settingsPos.y = 480.f;
    m_settingsPos.x = (m_screenWidth - m_settingsBtn.getGlobalBounds().size.x) / 2.0f;
    m_settingsBtn.setPosition(m_settingsPos);

    m_exitPos.y = 610.f;
    m_exitPos.x = (m_screenWidth - m_exitBtn.getGlobalBounds().size.x) / 2.0f;
    m_exitBtn.setPosition(m_exitPos);
}

void Menu::updateHover(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    sf::FloatRect playBounds(m_playPos, m_playBtn.getLocalBounds().size);
    sf::FloatRect settingsBounds(m_settingsPos, m_settingsBtn.getLocalBounds().size);
    sf::FloatRect exitBounds(m_exitPos, m_exitBtn.getLocalBounds().size);
    // --- PLAY BUTONU KONTROLÜ ---
    if (playBounds.contains(mouseFloat)) {
        // Çerçevenin içindeki resmi 2. resimle değiştir ve 1 piksel aşağı kaydır
        m_playBtn.setTexture(m_graphic.getTexture("play_button2")); 
        m_playBtn.setPosition({m_playPos.x, m_playPos.y + 2.f});
    } else {
        // Fare çekilince orijinal resme ve orijinal konuma dön
        m_playBtn.setTexture(m_graphic.getTexture("play_button1")); 
        m_playBtn.setPosition(m_playPos);
    }

    // --- SETTINGS BUTONU KONTROLÜ ---
    if (settingsBounds.contains(mouseFloat)) {
        m_settingsBtn.setTexture(m_graphic.getTexture("settings_button2"));
        m_settingsBtn.setPosition({m_settingsPos.x, m_settingsPos.y + 2.f});
    } else {
        m_settingsBtn.setTexture(m_graphic.getTexture("settings_button1"));
        m_settingsBtn.setPosition(m_settingsPos);
    }

    // --- EXIT BUTONU KONTROLÜ ---
    if (exitBounds.contains(mouseFloat)) {
        m_exitBtn.setTexture(m_graphic.getTexture("exit_button2"));
        m_exitBtn.setPosition({m_exitPos.x, m_exitPos.y + 2.f});
    } else {
        m_exitBtn.setTexture(m_graphic.getTexture("exit_button1"));
        m_exitBtn.setPosition(m_exitPos);
    }
}

MenuResult Menu::handleInput(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    if (m_playBtn.getGlobalBounds().contains(mouseFloat)) return MenuResult::Play;
    if (m_settingsBtn.getGlobalBounds().contains(mouseFloat)) return MenuResult::Settings;
    if (m_exitBtn.getGlobalBounds().contains(mouseFloat)) return MenuResult::Exit;

    return MenuResult::None;
}

void Menu::draw(sf::RenderWindow& window) const {
    window.draw(m_logoSprite);
    window.draw(m_playBtn);
    window.draw(m_settingsBtn);
    window.draw(m_exitBtn);
}