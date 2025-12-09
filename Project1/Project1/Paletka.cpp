#include "Paletka.h"

Paletka::Paletka(int x_in, int y_in, int szerokosc_in, int vx_in)
    : sf::RectangleShape(sf::Vector2f(szerokosc_in, 10.f))
{
    x = x_in;
    y = y_in;
    szerokosc = szerokosc_in;
    vx = vx_in;

    this->setOrigin(szerokosc / 2.0f, 5.0f);
    this->setPosition(sf::Vector2f(x, y));
    this->setFillColor(sf::Color::White);
}

void Paletka::przesunLewo() { x -= vx; }
void Paletka::przesunPrawo() { x += vx; }

void Paletka::ograniczRuch(int width) {
    int polSzerokosc = szerokosc / 2;

    if (x - polSzerokosc < 0) { x = polSzerokosc; }
    if (x + polSzerokosc > width) { x = width - polSzerokosc; }

    // POPRAWKA (Linia 37): U¿ycie sf::Vector2f
    this->setPosition(sf::Vector2f(x, y));
}

void Paletka::setPosition(sf::Vector2f pos) {
    x = (int)pos.x;
    y = (int)pos.y;
    // POPRAWKA (Linia 44): Poprawne wywo³anie odziedziczonej metody
    sf::RectangleShape::setPosition(pos);
}

sf::Vector2f Paletka::getPosition() const {
    return sf::Vector2f(x, y);
}

void Paletka::resetPosition(int initialX) {
    x = initialX;
    // POPRAWKA (Linia 55): U¿ycie sf::Vector2f
    sf::RectangleShape::setPosition(sf::Vector2f(x, y));
}