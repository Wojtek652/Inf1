#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Pilka.h"
#include "Paletka.h"
#include "Block.h"

class Game
{
public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target) const;
    void resetGame();

    bool checkGameOver() const;

    // POPRAWKA C2248: Sta³e musz¹ byæ publiczne
    static const int WIDTH = 800;
    static const int HEIGHT = 600;

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Block>& getBloki() { return m_bloki; }

private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Block> m_bloki;

    void initBlocks();
    void checkCollision();
};

#endif // GAME_H