// src/ai/AlphaBetaAI.hpp
#pragma once

#include "AI.hpp"
#include "../MoveGenerator.hpp"
#include "../Board.hpp"
#include <limits>
#include <vector>

namespace ai {

class AlphaBetaAI2 : public AI {
public:
    // bestehender Konstruktor mit Tiefe-Parameter
    AlphaBetaAI2(int maxDepth);

    // neuer Default-Konstruktor mit fester Tiefe (hier: 5)
    AlphaBetaAI2() : AlphaBetaAI2(6) {}

    Move chooseMove(const Board& board, Color side) override;
private:
    int _maxDepth;
    int evaluate(const ::Board& board, ::Color side);
    int alphaBeta(::Board board, ::Color side, int depth, int alpha, int beta);
};

} // namespace ai
