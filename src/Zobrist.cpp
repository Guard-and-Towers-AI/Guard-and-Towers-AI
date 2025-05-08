// === Zobrist.cpp ===
#include "Zobrist.hpp"
#include "Board.hpp"
#include <random>

namespace ai {

std::array<std::array<uint64_t, 64>, 2> zobristPiece;
uint64_t zobristSide;

void initZobrist() {
    std::mt19937_64 rng(0xDEADBEEF);
    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < 64; ++i)
            zobristPiece[c][i] = rng();
    zobristSide = rng();
}

uint64_t computeZobrist(const Board& b) {
    uint64_t h = 0;
    for (int sq = 0; sq < 49; ++sq) {
        if (b.stackBB[0] & (1ULL << sq)) h ^= zobristPiece[0][sq];
        if (b.stackBB[1] & (1ULL << sq)) h ^= zobristPiece[1][sq];
        if (b.guardBB[0] & (1ULL << sq)) h ^= zobristPiece[0][sq];
        if (b.guardBB[1] & (1ULL << sq)) h ^= zobristPiece[1][sq];
    }
    if (b.sideToMove() == Color::Blue) h ^= zobristSide;
    return h;
}

} // namespace ai
