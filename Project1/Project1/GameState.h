#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>

class Pilka;
class Paletka;
class Block;

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
public:
    void capture(const Paletka& p, const Pilka& b, const std::vector<Block>& blocks);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& p, Pilka& b, std::vector<Block>& blocks) const;

private:
    sf::Vector2f m_paddlePosition;
    sf::Vector2f m_ballPosition;
    sf::Vector2f m_ballVelocity;
    std::vector<BlockData> m_blocks;
};

#endif // GAMESTATE_H