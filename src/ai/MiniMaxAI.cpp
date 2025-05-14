#include "MinimaxAI.hpp"
#include "../Board.hpp"
#include "../MoveGenerator.hpp"
#include "AIRegistry.hpp"
#include <chrono>
#include <climits>
#include <iostream>

REGISTER_AI(ai::MinimaxAI)

namespace ai {

MinimaxAI::MinimaxAI(int maxDepth)
  : _maxDepth(maxDepth)
  , _nodes(0)
{}

::Move MinimaxAI::chooseMove(const ::Board& board, ::Color side) {
    // 1) Zugliste generieren
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    if (moves.empty()) return ::Move{};

    // 2) Root-Suche
    ::Move bestMove = moves[0];
    int bestScore = INT_MIN;
    _nodes = 0;
    auto t0 = std::chrono::high_resolution_clock::now();

    for (auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        int score = minimax(tmp, _maxDepth - 1, side, /*maximizing=*/false);
        if (score > bestScore) {
            bestScore = score;
            bestMove  = m;
        }
    }

    auto t1 = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    std::cout
      << "[Minimax] depth=" << _maxDepth
      << "  best=" << MoveGenerator::toString(bestMove)
      << "  nodes=" << _nodes
      << "  time=" << ms << "ms\n";

    return bestMove;
}

int MinimaxAI::eval(const ::Board& board, ::Color side) {
    // 1) Spielende abfragen
    if (board.isGameOver()) {
        return board.winner() == side ? +10000 : -10000;
    }

    // 2) Einfacher Schlag-Bonus: -1 × Anzahl gegnerischer Steine
    ::Color enemy = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);
    int count = 0;
    for (int sq = 0; sq < 49; ++sq) {
        if (board.hasStack(enemy, sq) || board.hasGuard(enemy, sq)) {
            ++count;
        }
    }
    return -count;
}

int MinimaxAI::minimax(::Board board, int depth, ::Color side, bool maximizing) {
    ++_nodes;
    if (depth == 0 || board.isGameOver()) {
        return eval(board, side);
    }

    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    int best = maximizing ? INT_MIN : INT_MAX;

    for (auto &m : moves) {
        board.makeMove(m);
        int v = minimax(board, depth - 1, side, !maximizing);
        if (maximizing) best = std::max(best, v);
        else           best = std::min(best, v);
    }
    return best;
}

} // namespace ai
