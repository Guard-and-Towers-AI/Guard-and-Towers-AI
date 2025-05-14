#pragma once
#include "AI.hpp"
#include <cstdint>

namespace ai {

class MinimaxAI : public AI {
public:
    explicit MinimaxAI(int maxDepth = 4);
    ::Move chooseMove(const ::Board& board, ::Color side) override;

private:
    int _maxDepth;
    uint64_t _nodes;

    int eval(const ::Board& board, ::Color side);
    int minimax(::Board board, int depth, ::Color side, bool maximizing);
};

} // namespace ai
