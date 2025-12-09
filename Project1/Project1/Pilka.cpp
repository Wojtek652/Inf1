#include "Pilka.h"

Pilka::Pilka(int x_in, int y_in, int Vx_in, int Vy_in, int radius_in)
    : sf::CircleShape(radius_in)
{
    x = x_in;
    y = y_in;
    Vx = Vx_in;
    Vy = Vy_in;
    radius = radius_in;

    this->setOrigin((float)radius, (float)radius);
    this->setPosition((float)x, (float)y);
    this->setFillColor(sf::Color::Cyan);
}

void Pilka::przesun() {
    x = x + Vx;
    y = y + Vy;
    this->setPosition((float)x, (float)y);
}

void Pilka::odbijX() { Vx = -Vx; }
void Pilka::odbijY() { Vy = -Vy; }

// Pi³ka nie odbija siê od dolnej krawêdzi, jeœli checkBottom jest false (Obs³uga przegranej)
bool Pilka::kolizjaSciana(int width, int height, bool checkBottom) {
    bool odbicie = false;

    // Kolizja ze œcianami pionowymi (lewa/prawa)
    if (x - radius <= 0 || x + radius >= width) {
        odbijX();
        odbicie = true;
    }
    // Kolizja z górn¹ krawêdzi¹
    if (y - radius <= 0) {
        odbijY();
        odbicie = true;
    }
    // Kolizja z doln¹ krawêdzi¹ (Standardowe odbicie jest tylko, gdy checkBottom jest true)
    if (checkBottom && y + radius >= height) {
        odbijY();
        odbicie = true;
    }

    return odbicie;
}

sf::Vector2f Pilka::getPosition() const { return sf::Vector2f((float)x, (float)y); }
sf::Vector2f Pilka::getVelocity() const { return sf::Vector2f((float)Vx, (float)Vy); }

void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel) {
    x = (int)pos.x;
    y = (int)pos.y;
    Vx = (int)vel.x;
    Vy = (int)vel.y;
    this->setPosition(pos);
}

void Pilka::resetPosition(int initialX, int initialY) {
    x = initialX;
    y = initialY;
    Vx = 5;
    Vy = 5;
    this->setPosition((float)x, (float)y);
}