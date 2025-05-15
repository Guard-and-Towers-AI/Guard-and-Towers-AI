#include "MinimaxAI.hpp"
#include "AIRegistry.hpp"

#include <chrono>
#include <climits>
#include <iostream>

REGISTER_AI(ai::MinimaxAI)

namespace ai {

MinimaxAI::MinimaxAI(int maxDepth)
  : _maxDepth(maxDepth)
  , _nodeCount(0)
{}

::Move MinimaxAI::chooseMove(const ::Board& board, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    if (moves.empty()) return ::Move{};

    ::Move finalBest        = moves[0];
    int     lastCompleteDepth = 0;

    for (int depth = 1; depth <= _maxDepth; ++depth) {
        // reset pro Tiefe
        _nodeCount = 0;

        auto start = std::chrono::high_resolution_clock::now();
        ::Move bestAtDepth = minimaxRoot(board, depth, side);
        auto end   = std::chrono::high_resolution_clock::now();

        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        std::cout << "[IterDeep] depth=" << depth
                  << "  best="  << MoveGenerator::toString(bestAtDepth)
                  << "  nodes=" << _nodeCount
                  << "  time="  << ms << "ms\n";

        finalBest        = bestAtDepth;
        lastCompleteDepth = depth;
    }

    std::cout << "[IterDeep] letzte fertige Tiefe=" << lastCompleteDepth << "\n";
    return finalBest;
}

::Move MinimaxAI::minimaxRoot(const ::Board& board, int depth, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    ::Move bestMove = moves.empty() ? ::Move{} : moves[0];
    int     bestScore = INT_MIN;

    for (const auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        int score = minimax(tmp, depth - 1, /*maximizing=*/false, side);
        if (score > bestScore) {
            bestScore = score;
            bestMove  = m;
        }
    }
    return bestMove;
}

int MinimaxAI::minimax(::Board board,
                       int depth,
                       bool maximizing,
                       ::Color side) {
    // jeder rekursive Aufruf ist ein Knoten


    if (depth == 0) {
        ++_nodeCount;
        return eval(board, side);
    }

    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    if (maximizing) {
        int best = INT_MIN;
        for (auto &m : moves) {
            ::Board tmp = board; tmp.makeMove(m);
            best = std::max(best, minimax(tmp, depth - 1, false, side));
        }
        return best;
    } else {
        int best = INT_MAX;
        for (auto &m : moves) {
            ::Board tmp = board; tmp.makeMove(m);
            best = std::min(best, minimax(tmp, depth - 1, true, side));
        }
        return best;
    }
}

int MinimaxAI::eval(const ::Board& board, ::Color side) const {
    ::Color enemy = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);

    if (board.isGameOver()) {
        return board.winner() == side ? +10000000 : -10000000;
    }

    int score = 0;
    // … (Deine komplette Heuristik hier) …
    return score;
}

} // namespace ai
