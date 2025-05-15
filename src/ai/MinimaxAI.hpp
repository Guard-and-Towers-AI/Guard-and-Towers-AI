#ifndef MINIMAX_AI_HPP
#define MINIMAX_AI_HPP

#include "AI.hpp"
#include <chrono>

namespace ai {

class MinimaxAI : public AI {
public:
    // maxDepth: maximale Tiefe für iteratives Deepening
    explicit MinimaxAI(int maxDepth = 6);

    // Minimax mit iterativem Deepening (ohne Alpha-Beta)
    ::Move chooseMove(const ::Board& board, ::Color side) override;

private:
    int _maxDepth;
    size_t _nodeCount;

    // Minimax ohne Cutoffs
    ::Move minimaxRoot(const ::Board& board, int depth, ::Color side);
    int minimax(::Board board,
                int depth,
                bool maximizing,
                ::Color side);

    // Bewertungsfunktion gemäß Spezifikation (inkl. Game-Over-Handling nur in Eval)
    int eval(const ::Board& board, ::Color side) const;

    // Ziel-Felder für Guard (Gegnerische Basis)
    static constexpr int RED_GOAL_SQ  = 6 * 7 + 3; // D7
    static constexpr int BLUE_GOAL_SQ = 0 * 7 + 3; // D1
};

} // namespace ai

#endif // MINIMAX_AI_HPP