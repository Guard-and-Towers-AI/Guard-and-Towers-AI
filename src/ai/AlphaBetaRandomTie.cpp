#include "AIRegistry.hpp"
#include "AlphaBetaRandomTie.hpp"
#include "MoveGenerator.hpp"
#include <limits>
#include <random>
#include <functional>

REGISTER_AI(ai::AlphaBetaRandomTie)

namespace ai {

static std::mt19937_64 rng{std::random_device{}()};

// gleiche Heuristik wie in AlphaBetaAI
static int heuristicEvaluate(const Board& board, Color us) {
    if (board.isGameOver()) {
        return (board.winner() == us) ? +1000000 : -1000000;
    }
    int score = 0;
    Color them = (us == Color::Red ? Color::Blue : Color::Red);
    for (int sq = 0; sq < 49; ++sq) {
        if (board.hasStack(us, sq))    score += board.heightAt(sq);
        if (board.hasStack(them, sq))  score -= board.heightAt(sq);
    }
    return score;
}

Move AlphaBetaRandomTie::chooseMove(const Board& board, Color us) {
    struct Scored {
        Move mv;
        int  score;
        Scored(const Move& m, int s): mv(m), score(s) {}
    };

    std::vector<Scored> bests;
    int bestScore = std::numeric_limits<int>::min();

    std::function<int(const Board&,int,int,Color)> ab;
    ab = [&](const Board& b, int depth, int alpha, Color side) -> int {
        if (depth == 0 || b.isGameOver())
            return heuristicEvaluate(b, us);

        std::vector<Move> moves;
        MoveGenerator::generate(b, moves);

        int value = (side == us)
                    ? std::numeric_limits<int>::min()
                    : std::numeric_limits<int>::max();
        Color next = (side == Color::Red ? Color::Blue : Color::Red);

        for (auto const& mv : moves) {
            Board b2 = b;
            b2.makeMove(mv);
            int child = ab(b2, depth-1, alpha, next);

            if (side == us) {
                value = std::max(value, child);
                alpha = std::max(alpha, value);

                if (depth == m_depth) {
                    if (child > bestScore) {
                        bestScore = child;
                        bests.clear();
                        bests.emplace_back(mv, child);
                    }
                    else if (child == bestScore) {
                        bests.emplace_back(mv, child);
                    }
                }
            } else {
                value = std::min(value, child);
            }
        }
        return value;
    };

    ab(board, m_depth,
       std::numeric_limits<int>::min(),
       us);

    if (!bests.empty()) {
        std::uniform_int_distribution<size_t> dist(0, bests.size()-1);
        return bests[dist(rng)].mv;
    }

    std::vector<Move> all;
    MoveGenerator::generate(board, all);
    if (all.empty()) return Move{};
    std::uniform_int_distribution<size_t> dist2(0, all.size()-1);
    return all[dist2(rng)];
}

} // namespace ai