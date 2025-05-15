#ifndef MINIMAX_AI_HPP
#define MINIMAX_AI_HPP

#include "AI.hpp"
#include "../Board.hpp"
#include "../MoveGenerator.hpp"
#include <cstdint>
#include <vector>

namespace ai {

// Perft-Funktion bleibt unverändert
inline uint64_t perft(const ::Board& board, int depth) {
    if (depth == 0 || board.isGameOver()) return 1;
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    uint64_t nodes = 0;
    for (auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        nodes += perft(tmp, depth - 1);
    }
    return nodes;
}

class MinimaxAI : public AI {
public:
    explicit MinimaxAI(int maxDepth = 6);

    ::Move chooseMove(const ::Board& board, ::Color side) override;

private:
    int      _maxDepth;
    uint64_t _nodeCount;     // Zählung pro Iteration

    ::Move  minimaxRoot(const ::Board& board, int depth, ::Color side);
    int     minimax(::Board board, int depth, bool maximizing, ::Color side);
    int     eval(const ::Board& board, ::Color side) const;

    static constexpr int RED_GOAL_SQ  = 6 * 7 + 3; // D7
    static constexpr int BLUE_GOAL_SQ = 0 * 7 + 3; // D1
};

} // namespace ai

#endif // MINIMAX_AI_HPP
