#include "Block.h"
#include <iostream>

const std::array<sf::Color, 4> Block::m_colorLUT = {
    sf::Color::Transparent, sf::Color::Red, sf::Color::Yellow, sf::Color::Blue
};

Block::Block(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : sf::RectangleShape(rozmiar), m_punktyZycia(L), m_jestZniszczony(false)
{
    this->setPosition(startPos);
    this->setSize(rozmiar);
    this->setOutlineThickness(2.f);
    this->setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

int Block::getHP() const { return m_punktyZycia; }
bool Block::isDestroyed() const { return m_jestZniszczony; }

void Block::aktualizujKolor()
{
    int index = std::min(m_punktyZycia, (int)m_colorLUT.size() - 1);
    if (index < 0) index = 0;
    this->setFillColor(m_colorLUT[index]);
}

void Block::trafienie()
{
    if (m_jestZniszczony) return;
    m_punktyZycia--;

    if (m_punktyZycia <= 0) {
        m_jestZniszczony = true;
        this->setFillColor(m_colorLUT[0]);
        this->setOutlineColor(sf::Color::Transparent);
    }
    aktualizujKolor();
}

void Block::draw(sf::RenderTarget& target) const
{
    if (!m_jestZniszczony) target.draw(*this);
}