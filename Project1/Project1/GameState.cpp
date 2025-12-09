#include "GameState.h"
#include <iostream>
#include "Pilka.h" 
#include "Paletka.h" 
#include "Block.h" 
#include <algorithm>

const float BLOCK_WIDTH_DEF = 129.33f;
const float BLOCK_HEIGHT_DEF = 25.0f;

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Block>& stones) {
    m_paddlePosition = p.getPosition();
    m_ballPosition = b.getPosition();
    m_ballVelocity = b.getVelocity();

    m_blocks.clear();
    for (const auto& stone : stones) {
        if (!stone.isDestroyed()) {
            m_blocks.push_back({
                stone.getPosition().x,
                stone.getPosition().y,
                stone.getHP()
                });
        }
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    file << "PADDLE " << m_paddlePosition.x << " " << m_paddlePosition.y << "\n";
    file << "BALL " << m_ballPosition.x << " " << m_ballPosition.y << " "
        << m_ballVelocity.x << " " << m_ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << m_blocks.size() << "\n";

    for (const auto& block : m_blocks) {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label;
    int blocksCount = 0;

    if (!(file >> label >> m_paddlePosition.x >> m_paddlePosition.y) || label != "PADDLE") return false;
    if (!(file >> label >> m_ballPosition.x >> m_ballPosition.y >> m_ballVelocity.x >> m_ballVelocity.y) || label != "BALL") return false;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT") return false;

    m_blocks.clear();
    for (int i = 0; i < blocksCount; ++i) {
        BlockData data;
        if (!(file >> data.x >> data.y >> data.hp)) return false;
        m_blocks.push_back(data);
    }

    file.close();
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Block>& stones) const {

    p.setPosition(m_paddlePosition);
    b.reset(m_ballPosition, m_ballVelocity);

    stones.clear();
    sf::Vector2f size(BLOCK_WIDTH_DEF, BLOCK_HEIGHT_DEF);

    for (const auto& data : m_blocks) {
        stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
    }
}