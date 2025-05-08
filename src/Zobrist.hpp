#ifndef ZOBRIST_HPP
#define ZOBRIST_HPP

#include <cstdint>
#include <array>

namespace ai {
  class Board;    // ← Forward-Deklaration statt Include
}

namespace ai {

extern std::array<std::array<uint64_t, 64>, 2> zobristPiece;
extern uint64_t zobristSide;

void initZobrist();
uint64_t computeZobrist(const Board& board);

} // namespace ai

#endif // ZOBRIST_HPP
