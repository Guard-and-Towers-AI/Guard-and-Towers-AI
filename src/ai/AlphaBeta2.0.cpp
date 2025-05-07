// src/ai/AlphaBetaAI.cpp
#include "AlphaBeta2.0.hpp"
#include "../MoveGenerator.hpp"
#include "AIRegistry.hpp"
#include <cmath>

REGISTER_AI(ai::AlphaBetaAI2)

namespace ai {
AlphaBetaAI2::AlphaBetaAI2(int maxDepth)
  : _maxDepth(maxDepth)
{}

::Move AlphaBetaAI2::chooseMove(const ::Board& board, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    if (moves.empty())
        return ::Move{};  // kein Zug möglich

    // Starte mit dem ersten Zug als Default
    ::Move best = moves[0];
    int bestScore = std::numeric_limits<int>::min();

    for (auto& mv : moves) {
        ::Board tmp = board;
        tmp.makeMove(mv);
        int score = alphaBeta(tmp, side,
                              _maxDepth - 1,
                              std::numeric_limits<int>::min(),
                              std::numeric_limits<int>::max());
        if (score > bestScore) {
            bestScore = score;
            best = mv;
        }
    }
    return best;
}

int AlphaBetaAI2::alphaBeta(::Board board, ::Color side,
                           int depth, int alpha, int beta) {
    if (depth == 0 || board.isGameOver()) {
        return evaluate(board, side);
    }
    ::Color us = board.sideToMove();
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    if (us == side) {
        int value = std::numeric_limits<int>::min();
        for (auto& mv : moves) {
            ::Board tmp = board;
            tmp.makeMove(mv);
            value = std::max(value,
                             alphaBeta(tmp, side, depth - 1, alpha, beta));
            alpha = std::max(alpha, value);
            if (alpha >= beta) break;
        }
        return value;
    } else {
        int value = std::numeric_limits<int>::max();
        for (auto& mv : moves) {
            ::Board tmp = board;
            tmp.makeMove(mv);
            value = std::min(value,
                             alphaBeta(tmp, side, depth - 1, alpha, beta));
            beta = std::min(beta, value);
            if (beta <= alpha) break;
        }
        return value;
    }
}

int AlphaBetaAI2::evaluate(const ::Board& board, ::Color side) {
    if (board.isGameOver()) {
        return (board.winner() == side)
             ? +1000000
             : -1000000;
    }

    int score = 0;
    ::Color them = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);

    // Gewichtung für Material und Ziel-Distanz
    const int materialWeight = 1;
    const int goalWeight     = 5;

    // Zielquadrate aus GamePage
    static constexpr int RED_GOAL_SQ  = 3;   // D1
    static constexpr int BLUE_GOAL_SQ = 45;  // D7

    const int goalSqUs   = (side == ::Color::Red)   ? RED_GOAL_SQ
                                                    : BLUE_GOAL_SQ;
    const int goalSqThem = (side == ::Color::Red)   ? BLUE_GOAL_SQ
                                                    : RED_GOAL_SQ;
    int goalRowUs   = goalSqUs   / 7, goalColUs   = goalSqUs   % 7;
    int goalRowThem = goalSqThem / 7, goalColThem = goalSqThem % 7;
    const int maxGoalDist = 6 + 6;

    for (int sq = 0; sq < 49; ++sq) {
        int row = sq / 7;
        int col = sq % 7;
        int h   = board.heightAt(sq);

        if (board.hasStack(side, sq)) {
            score += materialWeight * h;
            int distGoal = std::abs(row - goalRowUs) + std::abs(col - goalColUs);
            score += goalWeight * (maxGoalDist - distGoal) * h;
        }
        if (board.hasStack(them, sq)) {
            score -= materialWeight * h;
            int distGoalThem = std::abs(row - goalRowThem) + std::abs(col - goalColThem);
            score -= goalWeight * (maxGoalDist - distGoalThem) * h;
        }
    }

    return score;
}

} // namespace ai