#include "MinimaxAI.hpp"
#include "AIRegistry.hpp"
#include <climits>
#include <iostream>

REGISTER_AI(ai::MinimaxAI)

namespace ai {

MinimaxAI::MinimaxAI(int maxDepth)
  : _maxDepth(maxDepth), _nodeCount(0)
{}

::Move MinimaxAI::chooseMove(const ::Board& board, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    if (moves.empty()) return ::Move{};

    ::Move finalBest = moves[0];
    int lastCompleteDepth = 0;
    for (int depth = 1; depth <= _maxDepth; ++depth) {
        _nodeCount = 1;
        auto start = std::chrono::high_resolution_clock::now();
        ::Move bestAtDepth = minimaxRoot(board, depth, side);
        auto end = std::chrono::high_resolution_clock::now();
        long ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        std::cout << "[IterDeep] depth=" << depth
                  << "  best=" << MoveGenerator::toString(bestAtDepth)
                  << "  nodes=" << _nodeCount
                  << "  time=" << ms << "ms" << "\n";

        finalBest = bestAtDepth;
        lastCompleteDepth = depth;
    }
    std::cout << "[IterDeep] letzte fertige Tiefe=" << lastCompleteDepth << "\n";
    return finalBest;
}

::Move MinimaxAI::minimaxRoot(const ::Board& board, int depth, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    ::Move bestMove = moves.empty() ? ::Move{} : moves[0];
    int bestScore = INT_MIN;
    for (const auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        int score = minimax(tmp, depth - 1, false, side);
        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}

int MinimaxAI::minimax(::Board board,
                       int depth,
                       bool maximizing,
                       ::Color side) {
    _nodeCount++; // Zähle jeden rekursiven Aufruf
    if (depth == 0) {
        return eval(board, side);
    }
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    if (maximizing) {
        int best = INT_MIN;
        for (const auto &m : moves) {
            ::Board tmp = board;
            tmp.makeMove(m);
            best = std::max(best, minimax(tmp, depth - 1, false, side));
        }
        return best;
    } else {
        int best = INT_MAX;
        for (const auto &m : moves) {
            ::Board tmp = board;
            tmp.makeMove(m);
            best = std::min(best, minimax(tmp, depth - 1, true, side));
        }
        return best;
    }
}

int MinimaxAI::eval(const ::Board& board, ::Color side) const {
    ::Color enemy = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);
    int score = 0;

    // 1) Spielende
    if (board.isGameOver()) {
        return board.winner() == side ? +10000000 : -10000000;
    }

    // 2) Material: Wächter und Türme
    score += 5000; // Wächter-Basiswert
    int ownTowers = 0, oppTowers = 0;
    for (int sq = 0; sq < 49; ++sq) {
        if (board.hasStack(side, sq)) ownTowers++;
        if (board.hasStack(enemy, sq)) oppTowers++;
    }
    score += 200 * ownTowers - 200 * oppTowers;

    // 3) Position: Center-Control
    for (int r = 2; r <= 4; ++r) for (int c = 2; c <= 4; ++c) {
        int sq = r * 7 + c;
        if (board.hasGuard(side, sq) || board.hasStack(side, sq)) score += 30;
        if (board.hasGuard(enemy, sq) || board.hasStack(enemy, sq)) score -= 30;
    }

    // 4) Guards Nähe zum gegnerischen Zielfeld
    int myGuardSq = -1;
    for (int sq = 0; sq < 49; ++sq) if (board.hasGuard(side, sq)) myGuardSq = sq;
    int gr = myGuardSq / 7, gc = myGuardSq % 7;
    int goalSq = (side == ::Color::Red ? RED_GOAL_SQ : BLUE_GOAL_SQ);
    int gr_goal = goalSq / 7, gc_goal = goalSq % 7;
    int distGoal = std::abs(gr - gr_goal) + std::abs(gc - gc_goal);
    score += (7 - distGoal) * 80; // erhöhte Gewichtung

    // 5) Türme in gleicher Reihe/Spalte wie Gegner-Wächter
    int oppGuardSq = -1;
    for (int sq = 0; sq < 49; ++sq) if (board.hasGuard(enemy, sq)) oppGuardSq = sq;
    int ogr = oppGuardSq / 7, ogc = oppGuardSq % 7;
    for (int sq = 0; sq < 49; ++sq) {
        if (board.hasStack(side, sq)) {
            int r = sq / 7, c = sq % 7;
            if (r == ogr || c == ogc) score += 40;
        }
        if (board.hasStack(enemy, sq)) {
            int r = sq / 7, c = sq % 7;
            if (r == ogr || c == ogc) score -= 40;
        }
    }

    // 6) Sicherheit: Türme um Wächter
    int protect = 0, threat = 0;
    for (int dr = -1; dr <= 1; ++dr) for (int dc = -1; dc <= 1; ++dc) {
        int r2 = gr + dr, c2 = gc + dc;
        if (r2 < 0 || r2 > 6 || c2 < 0 || c2 > 6) continue;
        int sq2 = r2 * 7 + c2;
        if (board.hasStack(side, sq2)) protect++;
        if (board.hasStack(enemy, sq2)) threat++;
    }
    score += protect * 100;
    score -= threat * 150;

    // 7) Mobilität: Anzahl eigener Züge
    std::vector<::Move> ownMoves;
    MoveGenerator::generate(board, ownMoves);
    score += static_cast<int>(ownMoves.size()) * 5;

    // 8) Angriffsdruck: Drohende Schlagzüge
    for (const auto &m : ownMoves) {
        if (board.hasGuard(enemy, m.to)) score += 2000;
        else if (board.hasStack(enemy, m.to)) score += 100; // reduziert
    }

    // 9) Verteidigungsdruck: Gegner droht
    std::vector<::Move> oppMoves;
    MoveGenerator::generate(board, oppMoves);
    for (const auto &m : oppMoves) {
        if (board.hasGuard(side, m.to)) score -= 2000;
        else if (board.hasStack(side, m.to)) score -= 100; // reduziert
    }

    return score;
}

} // namespace ai
