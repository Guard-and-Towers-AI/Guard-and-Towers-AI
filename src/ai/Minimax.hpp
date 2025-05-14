
// src/ai/Minimax.hpp
#pragma once

#include "AI.hpp"
#include "../Board.hpp"

namespace ai {

class MinimaxAI : public AI {
public:
    explicit MinimaxAI(int maxDepth = 5);
    ::Move chooseMove(const ::Board& board, ::Color side) override;

private:
    int _maxDepth;
    uint64_t _nodes;

    static constexpr int RED_GOAL_SQ  = 3;
    static constexpr int BLUE_GOAL_SQ = 45;

    int eval(const ::Board& board, ::Color side);
    int minimax(::Board board, int depth, ::Color side, bool maximizing);
    ::Move minimaxRoot(const ::Board& board, int depth, ::Color side);
};

} // namespace ai