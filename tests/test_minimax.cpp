#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <vector>

#include "Board.hpp"
#include "MoveGenerator.hpp"
#include "MinimaxAI.hpp"

// --- Perft-Konsistenztests ---

TEST(PerftConsistency, Depth1EqualsMoveCount) {
    ::Board board;
    // FEN: sechs leere Reihen, dann in Reihe 1 ein Blue-Guard auf F1
    ASSERT_TRUE(board.loadFEN("6RG/7/7/7/7/7/5BG1 b"));

    // generiere alle legalen Züge
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    // perft(depth=1) muss genau so viele Zustände zählen wie moves.size()
    uint64_t p1 = ai::perft(board, 1);
    EXPECT_EQ(p1, moves.size());
}

TEST(PerftConsistency, Depth2EqualsSumOfChildren) {
    ::Board board;
    ASSERT_TRUE(board.loadFEN("6RG/7/7/7/7/7/5BG1 b"));

    // p2 direkt
    uint64_t p2 = ai::perft(board, 2);

    // p2 durch Summe aller p1 auf den Children
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    uint64_t sum = 0;
    for (auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        std::vector<::Move> c1;
        MoveGenerator::generate(tmp, c1);
        sum += c1.size();
    }
    EXPECT_EQ(p2, sum);
}

TEST(PerftConsistency, Depth3EqualsSumOfDepth2Children) {
    ::Board board;
    // gleiche Ausgangsstellung wie bei Tiefe 1/2
    ASSERT_TRUE(board.loadFEN("6RG/7/7/7/7/7/5BG1 b"));

    // p3 direkt
    uint64_t p3 = ai::perft(board, 3);

    // p3 durch Summieren der perft(child,2)
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);

    uint64_t sum = 0;
    for (auto &m : moves) {
        ::Board tmp = board;
        tmp.makeMove(m);
        sum += ai::perft(tmp, 2);
    }
    EXPECT_EQ(p3, sum);
}

// --- Minimax-Basistests ---

// Hilfsfunktion: Wandelt alle Moves in Strings um
static std::vector<std::string> moveStrings(const ::Board& board) {
    std::vector<::Move> moves;
    MoveGenerator::generate(board, moves);
    std::vector<std::string> out;
    out.reserve(moves.size());
    for (auto &m : moves)
        out.push_back(MoveGenerator::toString(m));
    return out;
}

TEST(MinimaxBasic, ReturnsLegalMove) {
    ::Board board;
    ASSERT_TRUE(board.loadFEN("6RG/7/7/7/7/7/5BG1 b"));

    ai::MinimaxAI ai(3);
    ::Move chosen = ai.chooseMove(board, ::Color::Blue);
    std::string chosenStr = MoveGenerator::toString(chosen);

    auto legal = moveStrings(board);
    // chosenStr muss in legal vorhanden sein
    EXPECT_NE(std::find(legal.begin(), legal.end(), chosenStr), legal.end())
        << "Minimax returned illegal move: " << chosenStr;
}

TEST(MinimaxWinInOne, Depth1FindsImmediateWin) {
    ::Board board;
    // Blue-Guard auf D2, Ziel D1
    ASSERT_TRUE(board.loadFEN("6RG/7/7/7/7/7/3BG3 b"));

    ai::MinimaxAI ai(1);
    ::Move best = ai.chooseMove(board, ::Color::Blue);
    std::string bestStr = MoveGenerator::toString(best);

    // Der einzige Gewinnzug ist D2-D1-1
    EXPECT_EQ(bestStr, "D2-D1-1");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
