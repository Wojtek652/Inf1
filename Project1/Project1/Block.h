#ifndef BLOCK_H
#define BLOCK_H

#include <SFML/Graphics.hpp>
#include <array>
#include <algorithm>

class Block : public sf::RectangleShape
{
public:
    Block(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    bool isDestroyed() const;
    int getHP() const;

    // POPRAWKA C3668: Usuniêcie 'override'.
    void draw(sf::RenderTarget& target) const;

private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

    void aktualizujKolor();
};

#endif // BLOCK_H