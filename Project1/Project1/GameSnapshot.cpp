#include "GameSnapshot.h"
#include <fstream>
#include <iostream>

void GameSnapshot::capture(const Paletka& p, const Pilka& b, const std::vector<Block>& stones)
{
    paddlePos = { p.getX(), p.getY() };
    ballPos = { b.getX(), b.getY() };
    ballVel = { b.getVx(), b.getVy() };

    blocks.clear();
    for (const auto& s : stones) {
        blocks.push_back({ s.getX(), s.getY(), s.getHP() });
    }
}

bool GameSnapshot::saveToFile(const std::string& filename) const
{
    std::ofstream f(filename);
    if (!f.is_open()) return false;

    f << "PADDLE " << paddlePos.x << " " << paddlePos.y << "\n";
    f << "BALL " << ballPos.x << " " << ballPos.y << " "
        << ballVel.x << " " << ballVel.y << "\n";

    f << "BLOCKS " << blocks.size() << "\n";

    for (auto& b : blocks)
        f << b.x << " " << b.y << " " << b.hp << "\n";

    return true;
}

bool GameSnapshot::loadFromFile(const std::string& filename)
{
    std::ifstream f(filename);
    if (!f.is_open()) return false;

    std::string tag;

    f >> tag >> paddlePos.x >> paddlePos.y;
    f >> tag >> ballPos.x >> ballPos.y >> ballVel.x >> ballVel.y;

    int count;
    f >> tag >> count;

    blocks.clear();
    for (int i = 0; i < count; i++) {
        BlockData b{};
        f >> b.x >> b.y >> b.hp;
        blocks.push_back(b);
    }

    return true;
}

void GameSnapshot::apply(Paletka& p, Pilka& b, std::vector<Block>& stones)
{
    p.setPosition(paddlePos.x, paddlePos.y);
    b.reset(ballPos.x, ballPos.y, ballVel.x, ballVel.y);

    stones.clear();
    for (const auto& d : blocks) {
        stones.emplace_back(d.x, d.y, 70.f, 25.f, d.hp);
    }
}
