#ifndef PILKA_H
#define PILKA_H

#include <SFML/Graphics.hpp>

class Pilka : public sf::CircleShape {
public:
    Pilka(int x_in, int y_in, int Vx_in, int Vy_in, int radius_in);

    void przesun();

    sf::Vector2f getPosition() const;
    sf::Vector2f getVelocity() const;
    void reset(sf::Vector2f pos, sf::Vector2f vel);
    void resetPosition(int initialX, int initialY);

    bool kolizjaSciana(int width, int height, bool checkBottom);

    void odbijX();
    void odbijY();

    // NAPRAWA E0135/C2039: Przywracamy gettery u¿ywane w Game.cpp
    int getX() const { return x; }
    int getY() const { return y; }
    int getVX() const { return Vx; }
    int getVY() const { return Vy; }
    int getRADIUS() const { return radius; }

private:
    int x;
    int y;
    int Vx;
    int Vy;
    int radius;
};

#endif // PILKA_H