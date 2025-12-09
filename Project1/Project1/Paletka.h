#ifndef PALETKA_H
#define PALETKA_H

#include <SFML/Graphics.hpp>
#include <iostream>

class Paletka : public sf::RectangleShape {
public:
    Paletka(int x_in, int y_in, int szerokosc_in, int vx_in);

    void przesunLewo();
    void przesunPrawo();

    void setPosition(sf::Vector2f pos);
    sf::Vector2f getPosition() const;
    void resetPosition(int initialX);

    void ograniczRuch(int width);

    int getSzerokosc() const { return szerokosc; }

private:
    int x;
    int y;
    int szerokosc;
    int vx;
};

#endif // PALETKA_H