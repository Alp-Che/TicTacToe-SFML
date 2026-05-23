#include "ModeMenu.hpp"

ModeMenu::ModeMenu(const Graphic& graphic) 
    : m_graphic(graphic),
      m_normalBtn(graphic.getTexture("normal_1")),
      m_impossibleBtn(graphic.getTexture("impossible_1")),
      m_ghostBtn(graphic.getTexture("ghost_1")),
      m_playFriendBtn(graphic.getTexture("playfriend_1"))
{
    float startY = 100.f;
    float gap = 150.f;

    m_normalBtn.setScale({2.0f, 2.0f});
    m_impossibleBtn.setScale({2.0f, 2.0f});
    m_ghostBtn.setScale({2.0f, 2.0f});
    m_playFriendBtn.setScale({2.0f, 2.0f});

   
    // NORMAL MOD
    m_normalPos.y = startY;
    m_normalPos.x = (m_screenWidth - m_normalBtn.getGlobalBounds().size.x) / 2.0f;
    m_normalBtn.setPosition(m_normalPos);

    // IMPOSSIBLE MOD
    m_impossiblePos.y = startY + gap;
    m_impossiblePos.x = (m_screenWidth - m_impossibleBtn.getGlobalBounds().size.x) / 2.0f;
    m_impossibleBtn.setPosition(m_impossiblePos);

    // GHOST MOD
    m_ghostPos.y = startY + (gap * 2);
    m_ghostPos.x = (m_screenWidth - m_ghostBtn.getGlobalBounds().size.x) / 2.0f;
    m_ghostBtn.setPosition(m_ghostPos);

    // PLAY A FRIEND
    m_playFriendPos.y = startY + (gap * 3);
    m_playFriendPos.x = (m_screenWidth - m_playFriendBtn.getGlobalBounds().size.x) / 2.0f;
    m_playFriendBtn.setPosition(m_playFriendPos);

}

void ModeMenu::updateHover(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    sf::FloatRect normalBounds(m_normalPos, m_normalBtn.getGlobalBounds().size);
    sf::FloatRect impossibleBounds(m_impossiblePos, m_impossibleBtn.getGlobalBounds().size);
    sf::FloatRect ghostBounds(m_ghostPos, m_ghostBtn.getGlobalBounds().size);
    sf::FloatRect playFriendBounds(m_playFriendPos, m_playFriendBtn.getGlobalBounds().size);

    //NORMAL
    if (normalBounds.contains(mouseFloat)) {
        m_normalBtn.setTexture(m_graphic.getTexture("normal_2")); 
        m_normalBtn.setPosition({m_normalPos.x, m_normalPos.y + 2.f});
    } else {
        m_normalBtn.setTexture(m_graphic.getTexture("normal_1")); 
        m_normalBtn.setPosition(m_normalPos);
    }

    //IMPOSSIBLE MOD
    if (impossibleBounds.contains(mouseFloat)) {
        m_impossibleBtn.setTexture(m_graphic.getTexture("impossible_2"));
        m_impossibleBtn.setPosition({m_impossiblePos.x, m_impossiblePos.y + 2.f});
    } else {
        m_impossibleBtn.setTexture(m_graphic.getTexture("impossible_1"));
        m_impossibleBtn.setPosition(m_impossiblePos);
    }

    //GHOST MOD
    if (ghostBounds.contains(mouseFloat)) {
        m_ghostBtn.setTexture(m_graphic.getTexture("ghost_2"));
        m_ghostBtn.setPosition({m_ghostPos.x, m_ghostPos.y + 2.f});
    } else {
        m_ghostBtn.setTexture(m_graphic.getTexture("ghost_1"));
        m_ghostBtn.setPosition(m_ghostPos);
    }

    //PLAY A FRIEND
    if (playFriendBounds.contains(mouseFloat)) {
        m_playFriendBtn.setTexture(m_graphic.getTexture("playfriend_2"));
        m_playFriendBtn.setPosition({m_playFriendPos.x, m_playFriendPos.y + 2.f});
    } else {
        m_playFriendBtn.setTexture(m_graphic.getTexture("playfriend_1"));
        m_playFriendBtn.setPosition(m_playFriendPos);
    }
}

ModeResult ModeMenu::handleInput(sf::Vector2i mousePos) {
    sf::Vector2f mouseFloat(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    if (m_normalBtn.getGlobalBounds().contains(mouseFloat)) return ModeResult::Normal;
    if (m_impossibleBtn.getGlobalBounds().contains(mouseFloat)) return ModeResult::Impossible;
    if (m_ghostBtn.getGlobalBounds().contains(mouseFloat)) return ModeResult::Ghost;
    if (m_playFriendBtn.getGlobalBounds().contains(mouseFloat)) return ModeResult::PlayFriend;

    return ModeResult::None;
}

void ModeMenu::draw(sf::RenderWindow& window) const {
    window.draw(m_normalBtn);
    window.draw(m_impossibleBtn);
    window.draw(m_ghostBtn);
    window.draw(m_playFriendBtn);
}