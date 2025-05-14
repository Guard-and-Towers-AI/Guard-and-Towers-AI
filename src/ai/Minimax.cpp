// src/ai/Minimax.cpp
#include "Minimax.hpp"
#include "../MoveGenerator.hpp"
#include "AIRegistry.hpp"
#include <chrono>
#include <climits>
#include <iostream>

REGISTER_AI(ai::MinimaxAI)

namespace ai {

MinimaxAI::MinimaxAI(int maxDepth)
  : _maxDepth(maxDepth), _nodes(0) {}

::Move MinimaxAI::chooseMove(const ::Board& board, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    if (moves.empty()) return ::Move{};

    ::Move finalBest = moves[0];
    int lastCompleteDepth = 0;

    for (int depth = 1; depth <= _maxDepth; ++depth) {
        _nodes = 0;
        auto t0 = std::chrono::high_resolution_clock::now();
        ::Move bestAtDepth = minimaxRoot(board, depth, side);
        auto t1 = std::chrono::high_resolution_clock::now();
        auto iterTime = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
        std::cout << "[IterDeep] depth=" << depth
                  << "  best=" << MoveGenerator::toString(bestAtDepth)
                  << "  nodes=" << _nodes
                  << "  time=" << iterTime << "ms\n";
        finalBest = bestAtDepth;
        lastCompleteDepth = depth;
    }

    std::cout << "[IterDeep] letzte fertige Tiefe=" << lastCompleteDepth << "\n";
    return finalBest;
}

::Move MinimaxAI::minimaxRoot(const ::Board& board, int depth, ::Color side) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    // Debug Tiefe 1: alle Züge
    if (depth == 1) {
        std::cout << "[Debug] Alle Moves für Tiefe 1:" << std::endl;
        for (auto &mv : moves) {
            std::cout << "  Move1: " << MoveGenerator::toString(mv) << std::endl;
        }
    }
    // Debug Tiefe 2: alle Zugpaare
    if (depth == 2) {
        std::cout << "[Debug] Alle Zugfolgen für Tiefe 2:" << std::endl;
        for (auto &m1 : moves) {
            std::cout << "  Move1: " << MoveGenerator::toString(m1) << std::endl;
            ::Board tmp1 = board;
            tmp1.makeMove(m1);
            std::vector<::Move> replies;
            MoveGenerator::generate(tmp1, replies);
            for (auto &m2 : replies) {
                std::cout << "    Move2: " << MoveGenerator::toString(m2) << std::endl;
            }
        }
    }

    ::Move best = moves[0];
    int bestScore = INT_MIN;
    bool foundWin = false;
    ::Move winningMove;

    for (auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        int sc = minimax(tmp, depth - 1, side, false);

        // Erkennen von Siegzug
        if (tmp.isGameOver() || tmp.hasGuard(side, RED_GOAL_SQ) || tmp.hasGuard(side, BLUE_GOAL_SQ)) {
            foundWin = true;
            winningMove = m;
        }
        if (!foundWin && sc > bestScore) {
            bestScore = sc;
            best = m;
        }
    }
    return foundWin ? winningMove : best;
}

int MinimaxAI::eval(const ::Board& board, ::Color side) {
    ::Color enemy = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);

    // Sieg/Verlust vollständig
    if (board.isGameOver()) {
        return board.winner() == side ? +100000 : -100000;
    }
    // Guard-Capture-Möglichkeit
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    for (auto &m : moves) {
        if (board.hasGuard(enemy, m.to)) {
            return +90000;
        }
    }
    // Goal erreicht?
    if (board.hasGuard(side, RED_GOAL_SQ) || board.hasGuard(side, BLUE_GOAL_SQ)) {
        return +80000;
    }
    // Stack-Capture-Count
    int captureStacks = 0;
    for (auto &m : moves) {
        if (board.hasStack(enemy, m.to)) captureStacks++;
    }
    if (captureStacks > 0) {
        return 100 * captureStacks;
    }
    // Baseline: -1 pro gegnerischem Stein
    int count = 0;
    for (int sq = 0; sq < 49; ++sq) {
        if (board.hasStack(enemy, sq) || board.hasGuard(enemy, sq)) count++;
    }
    return -count;
}

int MinimaxAI::minimax(::Board board, int depth, ::Color side, bool maximizing) {
    ++_nodes;
    ::Color enemy = (side == ::Color::Red ? ::Color::Blue : ::Color::Red);

    if (depth == 0 || board.isGameOver() ||
        board.hasGuard(side, RED_GOAL_SQ) || board.hasGuard(side, BLUE_GOAL_SQ) ||
        board.hasGuard(enemy, RED_GOAL_SQ) || board.hasGuard(enemy, BLUE_GOAL_SQ)) {
        return eval(board, side);
    }

    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    int best = maximizing ? INT_MIN : INT_MAX;
    for (auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        int v = minimax(tmp, depth - 1, side, !maximizing);
        best = maximizing ? std::max(best, v) : std::min(best, v);
    }
    return best;
}

} // namespace ai