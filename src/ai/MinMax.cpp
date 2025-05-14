#include "MinMax.hpp"
#include "../MoveGenerator.hpp"
#include <cmath>


#include "AIRegistry.hpp"

REGISTER_AI(ai::MinMax)

namespace ai {

MinMax::MinMax(int maxDepth)
  : _maxDepth(maxDepth)
{}

::Move MinMax::chooseMove(const ::Board& board, ::Color side) {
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
        int score = minmax(tmp, side,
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

int MinMax::minmax(::Board board, ::Color side,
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
                             minmax(tmp, side, depth - 1, alpha, beta));
            alpha = std::max(alpha, value);
        }
        return value;
    } else {
        int value = std::numeric_limits<int>::max();
        for (auto& mv : moves) {
            ::Board tmp = board;
            tmp.makeMove(mv);
            value = std::min(value,
                             minmax(tmp, side, depth - 1, alpha, beta));
            beta = std::min(beta, value);

        }
        return value;
    }
}

int MinMax::evaluate(const ::Board& board, ::Color side) {
    if (board.isGameOver()) {
        return (board.winner() == side) ? +1000000 : -1000000;
    }

    int score = 0;
    ::Color them = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);

    // 1) Gewichtungen
    const int materialWeight = 1;
   
    // Loop über alle Felder
    for (int sq = 0; sq < 49; ++sq) {
        int row = sq / 7;
        int col = sq % 7;
        int h   = board.heightAt(sq);

        // a) eigenes Material
        if (board.hasStack(side, sq)) {
            score += materialWeight * h;
        }

        // b) gegnerisches Material
        if (board.hasStack(them, sq)) {
            score -= materialWeight * h;
        }
    }

    return score;
}


} // namespace ai
