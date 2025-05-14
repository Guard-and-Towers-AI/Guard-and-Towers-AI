
#pragma once

#include "AI.hpp"
#include "../MoveGenerator.hpp"
#include "../Board.hpp"
#include <limits>
#include <vector>

namespace ai {

class MinMax : public AI {
public:
    // bestehender Konstruktor mit Tiefe-Parameter
    MinMax(int maxDepth);

    // neuer Default-Konstruktor mit fester Tiefe (hier: 5)
    MinMax() : MinMax(6) {}

    Move chooseMove(const Board& board, Color side) override;
private:
    int _maxDepth;
    int evaluate(const ::Board& board, ::Color side);
    int minmax(::Board board, ::Color side, int depth, int alpha, int beta);
};

} // namespace ai
