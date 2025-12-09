#include "Game.h"
#include <iostream>
#include <algorithm>

const int ILOSC_KOLUMN = 6;
const int ILOSC_WIERSZY = 7;
const float ROZMIAR_BLOKU_Y = 25.f;
const float PRZERWA = 2.f;
const float OFFSET_GORA = 50.f;
// U¿ywamy Game::WIDTH, które jest teraz publiczne
const float ROZMIAR_BLOKU_X = (Game::WIDTH - (ILOSC_KOLUMN - 1) * PRZERWA) / ILOSC_KOLUMN;


Game::Game()
    : m_paletka(WIDTH / 2, HEIGHT - 50, 100, 15),
    m_pilka(WIDTH / 2, HEIGHT / 2, 5, 5, 8)
{
    resetGame();
}

bool Game::checkGameOver() const {
    // Stan przegranej: Pi³ka spad³a poni¿ej dolnej krawêdzi planszy
    return m_pilka.getY() > HEIGHT;
}


void Game::initBlocks()
{
    m_bloki.clear();
    for (int y = 0; y < ILOSC_WIERSZY; ++y)
    {
        int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
        for (int x = 0; x < ILOSC_KOLUMN; ++x)
        {
            float posX = x * (ROZMIAR_BLOKU_X + PRZERWA);
            float posY = OFFSET_GORA + y * (ROZMIAR_BLOKU_Y + PRZERWA);

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::resetGame()
{
    m_pilka.resetPosition(WIDTH / 2, HEIGHT / 2);
    m_paletka.resetPosition(WIDTH / 2);
    initBlocks();
}


void Game::checkCollision()
{
    sf::FloatRect pilkaBounds = m_pilka.getGlobalBounds();
    sf::FloatRect paletkaBounds = m_paletka.getGlobalBounds();

    // 1. Kolizja Pi³ka-Paletka (Z Korekt¹ Zacinania)
    if (pilkaBounds.intersects(paletkaBounds))
    {
        // Korekta Zacinania: Ustawiamy Y pi³ki tu¿ nad paletk¹
        float newY = m_paletka.getPosition().y - m_pilka.getRADIUS() - 1;
        m_pilka.reset(sf::Vector2f(m_pilka.getPosition().x, newY), m_pilka.getVelocity());

        m_pilka.odbijY();
    }

    // 2. Kolizje Pi³ka-Bloki (Z Korekt¹ Zacinania)
    for (Block& block : m_bloki)
    {
        if (!block.isDestroyed())
        {
            sf::FloatRect blockBounds = block.getGlobalBounds();
            if (pilkaBounds.intersects(blockBounds))
            {
                block.trafienie();

                // Uproszczona Korekta: Przesuwamy pi³kê poza blok w osi Y
                float newY;
                if (m_pilka.getVY() > 0) { // Lecia³a w dó³, uderzy³a w górê bloku -> przenieœ nad
                    newY = blockBounds.top - m_pilka.getRADIUS() - 1;
                }
                else { // Lecia³a w górê, uderzy³a w dó³ bloku -> przenieœ pod
                    newY = blockBounds.top + blockBounds.height + m_pilka.getRADIUS() + 1;
                }
                m_pilka.reset(sf::Vector2f(m_pilka.getPosition().x, newY), m_pilka.getVelocity());

                m_pilka.odbijY();
                break;
            }
        }
    }

    // Usuwanie zniszczonych bloków
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Block& block) {
            return block.isDestroyed();
            }),
        m_bloki.end()
    );
}


void Game::update(sf::Time dt)
{
    m_pilka.przesun();
    m_paletka.ograniczRuch(WIDTH);

    // Nie sprawdzamy dolnej krawêdzi, bo zajmuje siê tym checkGameOver()
    m_pilka.kolizjaSciana(WIDTH, HEIGHT, false);
    checkCollision();
}

void Game::render(sf::RenderTarget& target) const
{
    target.draw(m_pilka);
    target.draw(m_paletka);

    for (const Block& block : m_bloki)
    {
        block.draw(target);
    }
}