#pragma once

#include "AI.hpp"

namespace ai {

class AlphaBetaRandomTie : public AI {
public:
    explicit AlphaBetaRandomTie(int depth)
      : m_depth(depth)
    {}

    Move chooseMove(const Board& board, Color us) override;

private:
    int m_depth;
};

} // namespace ai
