// src/ai/AlphaBetaAI.cpp
#include "AlphaBetaAI.hpp"
#include "../MoveGenerator.hpp"
#include "AIRegistry.hpp"

REGISTER_AI(ai::AlphaBetaAI)

namespace ai {

AlphaBetaAI::AlphaBetaAI(int maxDepth)
  : _maxDepth(maxDepth)
{}

::Move AlphaBetaAI::chooseMove(const ::Board& board, ::Color side) {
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

int AlphaBetaAI::alphaBeta(::Board board, ::Color side,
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

int AlphaBetaAI::evaluate(const ::Board& board, ::Color side) {
    // Sofort hohe Bewertung, falls Spiel schon vorbei ist
    if (board.isGameOver()) {
        return (board.winner() == side)
             ? +1000000   // Gewinn für uns
             : -1000000;  // Verlust für uns
    }

    // Normale Heuristik: Stapelhöhen-Differenz
    int score = 0;
    // Summe der Stapelhöhen
    for (int sq = 0; sq < 49; ++sq) {
        if (board.hasStack(side, sq)) score += board.heightAt(sq);
        // Gegenseite
        ::Color them = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);
        if (board.hasStack(them, sq)) score -= board.heightAt(sq);
    }
    return score;
}

} // namespace ai
