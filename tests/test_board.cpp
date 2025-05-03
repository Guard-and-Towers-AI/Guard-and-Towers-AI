#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "Board.hpp"
#include "MoveGenerator.hpp"
#include <set>
#include <string>

static std::set<std::string> run_test_cpp(const std::string& fen) {
    Board b; REQUIRE(b.loadFEN(fen));
    std::vector<Move> mv; MoveGenerator::generate(b,mv);
    std::set<std::string> s;
    for(auto &m:mv) s.insert(MoveGenerator::toString(m));
    return s;
}

TEST_CASE("test_A", "[MoveGen]") {
    auto actual = run_test_cpp("7/2r4RG3/3r13/7/7/2b11b32/1b21BG3 b");
    std::set<std::string> expected = { "E2-C2-3", "B1-A1-1", "B1-B2-1", "B1-B3-2", "B1-C1-1", "C2-B2-1", "C2-C1-1", "C2-C3-1", "C2-D2-1", "D1-C1", "D1-D2", "D1-E1", "E2-D2-1", "E2-E1-1", "E2-E3-1", "E2-E4-2", "E2-E5-3", "E2-F2-1", "E2-G2-2" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AA", "[MoveGen]") {
    auto actual = run_test_cpp("7/2r14/3b11RG1/3r13/7/2b11b12/3BG3 b");
    std::set<std::string> expected = { "C2-B2-1", "C2-C1-1", "C2-C3-1", "C2-D2-1", "D1-C1", "D1-D2", "D1-E1", "D5-C5-1", "D5-D4-1", "D5-D6-1", "D5-E5-1", "E2-D2-1", "E2-E1-1", "E2-E3-1", "E2-F2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AB", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/r11r11r11r1/1r11r11r11/7/1b11b11b11/b11b11b11b1/3BG3 r");
    std::set<std::string> expected = { "A6-A5-1", "A6-A7-1", "A6-B6-1", "B5-A5-1", "B5-B4-1", "B5-B6-1", "B5-C5-1", "C6-B6-1", "C6-C5-1", "C6-C7-1", "C6-D6-1", "D5-C5-1", "D5-D4-1", "D5-D6-1", "D5-E5-1", "D7-C7", "D7-D6", "D7-E7", "E6-D6-1", "E6-E5-1", "E6-E7-1", "E6-F6-1", "F5-E5-1", "F5-F4-1", "F5-F6-1", "F5-G5-1", "G6-F6-1", "G6-G5-1", "G6-G7-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AC", "[MoveGen]") {
    auto actual = run_test_cpp("r1r11RG1r1r1/3r33/3b23/7/7/4b12/b1b11BG1b1b1 r");
    std::set<std::string> expected = { "A7-A6-1", "A7-B7-2", "B7-A7-2", "B7-B6-1", "B7-C7-1", "D6-A6-3", "D6-B6-2", "D6-C6-1", "D6-E6-1", "D6-F6-2", "D6-G6-3", "D7-C7", "D7-E7", "F7-E7-1", "F7-F6-1", "F7-G7-2", "G7-F7-2", "G7-G6-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AD", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/1r25/7/3r3b42/1b1BG4/4b12/7 r");
    std::set<std::string> expected = { "B6-A6-1", "B6-B4-2", "B6-B5-1", "B6-B7-1", "B6-C6-1", "B6-D6-2", "D4-A4-3", "D4-B4-2", "D4-C4-1", "D4-D1-3", "D4-D2-2", "D4-D3-1", "D4-D5-1", "D4-D6-2", "D7-C7", "D7-D6", "D7-E7" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AF", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/7/7/r16/r16/7/b42BG3 b");
    std::set<std::string> expected = { "A1-A2-1", "A1-A3-2", "A1-B1-1", "A1-C1-2", "D1-C1", "D1-D2", "D1-E1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AI", "[MoveGen]") {
    auto actual = run_test_cpp("RG6/3b3r32/3r21b21/7/4r22/7/6BG r");
    std::set<std::string> expected = { "A7-A6", "A7-B7", "D5-B5-2", "D5-C5-1", "D5-D3-2", "D5-D4-1", "D5-E5-1", "D5-F5-2", "E3-C3-2", "E3-D3-1", "E3-E1-2", "E3-E2-1", "E3-E4-1", "E3-E5-2", "E3-F3-1", "E3-G3-2", "E6-E3-5", "E6-E4-2", "E6-E5-1", "E6-E7-1", "E6-F6-1", "E6-G6-2" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AJ", "[MoveGen]") {
    auto actual = run_test_cpp("7/r12RG2r1/7/3b33/7/2b24/3BG3 b");
    std::set<std::string> expected = { "C2-A2-2", "C2-B2-1", "C2-C1-1", "C2-C3-1", "C2-C4-2", "C2-D2-1", "C2-E2-2", "D1-C1", "D1-D2", "D1-E1", "D4-A4-3", "D4-B4-2", "D4-C4-1", "D4-D2-2", "D4-D3-1", "D4-D5-1", "D4-D6-2", "D4-E4-1", "D4-F4-2", "D4-G4-3" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AL", "[MoveGen]") {
    auto actual = run_test_cpp("7/4RG2/3r23/1r35/3b53/3BG3/7 b");
    std::set<std::string> expected = { "D2-C2", "D2-D1", "D2-E2", "D3-A3-3", "D3-B3-2", "D3-C3-1", "D3-D4-1", "D3-D5-2", "D3-E3-1", "D3-F3-2", "D3-G3-3" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_AM", "[MoveGen]") {
    auto actual = run_test_cpp("RGBG5/7/7/7/7/7/7 r");
    std::set<std::string> expected = { "A7-A6", "A7-B7" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_B", "[MoveGen]") {
    auto actual = run_test_cpp("3RG1r1r1/r1r1r11r12/3r13/7/3b33/2b11b12/3BG1b1b1 r");
    std::set<std::string> expected = { "A6-A5-1", "A6-A7-1", "A6-B6-2", "B6-A6-2", "B6-B5-1", "B6-B7-1", "B6-C6-2", "C6-B6-2", "C6-C5-1", "C6-C7-1", "C6-D6-1", "D5-C5-1", "D5-D4-1", "D5-D6-1", "D5-E5-1", "D7-C7", "D7-D6", "D7-E7", "E6-D6-1", "E6-E5-1", "E6-E7-1", "E6-F6-1", "F7-E7-1", "F7-F6-1", "F7-G7-2", "G7-F7-2", "G7-G6-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_B1", "[MoveGen]") {
    auto actual = run_test_cpp("3RG1r1r1/2r11r12/7/7/3r23/2b21b12/b11BG2b1b1 b");
    std::set<std::string> expected = { "A1-A2-1", "A1-B1-1", "C1-B1", "C1-D1", "C2-A2-2", "C2-B2-1", "C2-C3-1", "C2-C4-2", "C2-D2-1", "C2-E2-3", "E2-D2-1", "E2-E1-1", "E2-E3-1", "E2-F2-1", "F1-E1-1", "F1-F2-1", "F1-G1-2", "G1-F1-2", "G1-G2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_B6", "[MoveGen]") {
    auto actual = run_test_cpp("3RG1r1r1/7/7/7/7/7/3BG1b1b1 r");
    std::set<std::string> expected = { "D7-D6", "D7-C7", "D7-E7", "F7-F6-1", "F7-E7-1", "F7-G7-2", "G7-G6-1", "G7-F7-2" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_C", "[MoveGen]") {
    auto actual = run_test_cpp("3RG1r11/3r33/r23r12/7/b32b33/7/3BG2b1 b");
    std::set<std::string> expected = { "A3-A1-2", "A3-A2-1", "A3-A4-1", "A3-A5-2", "A3-B3-1", "A3-C3-2", "A3-D3-6", "D1-C1", "D1-D2", "D1-E1", "D3-A3-6", "D3-B3-2", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-D5-2", "D3-D6-3", "D3-E3-1", "D3-F3-2", "D3-G3-3", "G1-F1-1", "G1-G2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_F", "[MoveGen]") {
    auto actual = run_test_cpp("2RG4/5b21/4r22/3r23/2BG2b21/1r25/r16 b");
    std::set<std::string> expected = { "C3-B3", "C3-C2", "C3-C4", "C3-D3", "F3-D3-2", "F3-E3-1", "F3-F1-2", "F3-F2-1", "F3-F4-1", "F3-F5-2", "F3-G3-1", "F6-F4-2", "F6-D6-2", "F6-E6-1", "F6-F5-1", "F6-F7-1", "F6-G6-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_G", "[MoveGen]") {
    auto actual = run_test_cpp("4RG2/4r12/1b21b23/2r22r21/5b21/3BGb12/7 b");
    std::set<std::string> expected = { "B5-A5-1", "B5-B3-2", "B5-B4-1", "B5-B6-1", "B5-B7-2", "B5-C5-1", "B5-D5-4", "D2-C2", "D2-D1", "D2-D3", "D5-B5-4", "D5-C5-1", "D5-D3-2", "D5-D4-1", "D5-D6-1", "D5-D7-2", "D5-E5-1", "D5-F5-2", "E2-E1-1", "E2-E3-1", "E2-F2-1", "F3-D3-2", "F3-E3-1", "F3-F1-2", "F3-F2-1", "F3-G3-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_J", "[MoveGen]") {
    auto actual = run_test_cpp("r14r21/1r1r1RG3/4r12/7/2b1r1b12/1b22b22/3BG3 r");
    std::set<std::string> expected = { "A7-A6-1", "A7-B7-1", "B6-A6-1", "B6-B5-1", "B6-B7-1", "B6-C6-2", "C6-B6-2", "C6-C5-1", "C6-C7-1", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-E3-1", "D6-D5", "D6-D7", "D6-E6", "E5-D5-1", "E5-E4-1", "E5-E6-1", "E5-F5-1", "F7-D7-2", "F7-E7-1", "F7-F5-2", "F7-F6-1", "F7-G7-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_K", "[MoveGen]") {
    auto actual = run_test_cpp("b3r25/r26/RG6/7/7/7/BG6 b");
    std::set<std::string> expected = { "A1-A2", "A1-B1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_L", "[MoveGen]") {
    auto actual = run_test_cpp("r1r11RG1r1r1/2r14/4r22/7/3b23/2b14/b1b11BG1b1b1 b");
    std::set<std::string> expected = { "A1-A2-1", "A1-B1-2", "B1-A1-2", "B1-B2-1", "B1-C1-1", "C2-B2-1", "C2-C1-1", "C2-C3-1", "C2-D2-1", "D1-C1", "D1-D2", "D1-E1", "D3-B3-2", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-D5-2", "D3-E3-1", "D3-F3-2", "F1-E1-1", "F1-F2-1", "F1-G1-2", "G1-F1-2", "G1-G2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_M", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/7/3r53/7/3b43/7/3BG3 b");
    std::set<std::string> expected = { "D1-C1", "D1-D2", "D1-E1", "D3-A3-3", "D3-B3-2", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-E3-1", "D3-F3-2", "D3-G3-3" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_N", "[MoveGen]") {
    auto actual = run_test_cpp("3RG1r11/3r33/r36/7/b32b33/7/3BG2b1 b");
    std::set<std::string> expected = { "A3-A1-2", "A3-A2-1", "A3-A4-1", "A3-B3-1", "A3-C3-2", "A3-D3-6", "D1-C1", "D1-D2", "D1-E1", "D3-A3-6", "D3-B3-2", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-D5-2", "D3-D6-3", "D3-E3-1", "D3-F3-2", "D3-G3-3", "G1-F1-1", "G1-G2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_O", "[MoveGen]") {
    auto actual = run_test_cpp("r1r11RG3/6r1/3r11r21/7/3b23/1b15/b12BG1b1b1 b");
    std::set<std::string> expected = { "A1-A2-1", "A1-B1-1", "B2-A2-1", "B2-B1-1", "B2-B3-1", "B2-C2-1", "D1-C1", "D1-D2", "D1-E1", "D3-B3-2", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-D5-2", "D3-E3-1", "D3-F3-2", "F1-E1-1", "F1-F2-1", "F1-G1-2", "G1-F1-2", "G1-G2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_P", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/7/7/7/4b11b1/4r4r11/3BG1b11 b");
    std::set<std::string> expected = { "D1-C1", "D1-D2", "D1-E1", "E3-D3-1", "E3-E4-1", "E3-F3-1", "F1-E1-1", "F1-F2-1", "F1-G1-1", "G3-F3-1", "G3-G2-1", "G3-G4-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_Q", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/2r11r12/1r21r11r21/7/3b33/2b11b12/1b21BG3 b");
    std::set<std::string> expected = { "B1-A1-1", "B1-B2-1", "B1-B3-2", "B1-C1-1", "C2-B2-1", "C2-C1-1", "C2-C3-1", "C2-D2-1", "D1-C1", "D1-D2", "D1-E1", "D3-A3-3", "D3-B3-2", "D3-C3-1", "D3-D2-1", "D3-D4-1", "D3-D5-2", "D3-E3-1", "D3-F3-2", "D3-G3-3", "E2-D2-1", "E2-E1-1", "E2-E3-1", "E2-F2-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_R", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/3r33/3b33/7/7/7/3BG3 r");
    std::set<std::string> expected = { "D6-A6-3", "D6-B6-2", "D6-C6-1", "D6-E6-1", "D6-F6-2", "D6-G6-3", "D7-C7", "D7-E7" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_S", "[MoveGen]") {
    auto actual = run_test_cpp("7/1BG5/7/3r73/7/5RG1/7 r");
    std::set<std::string> expected = { "D4-A4-3", "D4-B4-2", "D4-C4-1", "D4-D1-3", "D4-D2-2", "D4-D3-1", "D4-D5-1", "D4-D6-2", "D4-D7-3", "D4-E4-1", "D4-F4-2", "D4-G4-3", "F2-E2", "F2-F1", "F2-F3", "F2-G2" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_T", "[MoveGen]") {
    auto actual = run_test_cpp("7/5r11/2BGRG1b11/5r11/1b1b2r33/7/7 b");
    std::set<std::string> expected = { "B3-A3-1", "B3-B2-1", "B3-B4-1", "B3-C3-3", "C3-B3-2", "C3-C1-2", "C3-C2-1", "C3-C4-1", "C5-B5", "C5-C4", "C5-C6", "C5-D5", "F5-E5-1", "F5-F4-1", "F5-F6-1", "F5-G5-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_Trainer", "[MoveGen]") {
    auto actual = run_test_cpp("r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r");
    std::set<std::string> expected = { "A7-A6-1", "A7-B7-2", "B7-A7-2", "B7-B6-1", "B7-C7-1", "C6-B6-1", "C6-C5-1", "C6-C7-1", "C6-D6-1", "D7-C7", "D7-D6", "D7-E7", "E6-D6-1", "E6-E5-1", "E6-E7-1", "E6-F6-1", "F7-E7-1", "F7-F6-1", "F7-G7-2", "G7-F7-2", "G7-G6-1", "D5-C5-1", "D5-D4-1", "D5-D6-1", "D5-E5-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_U", "[MoveGen]") {
    auto actual = run_test_cpp("7/6r3/1RG5/3b43/1r25/7/2BG3r1 r");
    std::set<std::string> expected = { "B3-A3-1", "B3-B1-2", "B3-B2-1", "B3-B4-1", "B3-C3-1", "B3-D3-2", "B5-A5", "B5-B4", "B5-B6", "B5-C5", "G1-F1-1", "G1-G2-1", "G6-D6-3", "G6-E6-2", "G6-F6-1", "G6-G3-3", "G6-G4-2", "G6-G5-1", "G6-G7-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_V", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/2r14/b2r11b22r2/1r15/7/2b14/3BG2b2 b");
    std::set<std::string> expected = { "A5-A3-2", "A5-A4-1", "A5-A6-1", "A5-A7-2", "A5-B5-1", "C2-B2-1", "C2-C1-1", "C2-C3-1", "C2-D2-1", "D1-C1", "D1-D2", "D1-E1", "D5-B5-2", "D5-C5-1", "D5-D3-2", "D5-D4-1", "D5-D6-1", "D5-D7-2", "D5-E5-1", "D5-F5-2", "G1-E1-2", "G1-F1-1", "G1-G2-1", "G1-G3-2" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_W", "[MoveGen]") {
    auto actual = run_test_cpp("3RG1r21/7/3r53/7/3b53/7/1b21BG3 r");
    std::set<std::string> expected = { "D5-A5-3", "D5-B5-2", "D5-C5-1", "D5-D4-1", "D5-D6-1", "D5-E5-1", "D5-F5-2", "D5-G5-3", "D7-C7", "D7-D6", "D7-E7", "F7-E7-1", "F7-F5-2", "F7-F6-1", "F7-G7-1" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_X", "[MoveGen]") {
    auto actual = run_test_cpp("7/7/4b22/3b1RGb11/4BG2/7/r26 r");
    std::set<std::string> expected = { "A1-A2-1", "A1-A3-2", "A1-B1-1", "A1-C1-2", "E4-D4", "E4-E3", "E4-E5", "E4-F4" };
    REQUIRE(actual == expected);
}

TEST_CASE("test_Z", "[MoveGen]") {
    auto actual = run_test_cpp("3RG3/7/7/7/7/3b53/3BG3 b");
    std::set<std::string> expected = { "D1-C1", "D1-E1", "D2-A2-3", "D2-B2-2", "D2-C2-1", "D2-D3-1", "D2-D4-2", "D2-D5-3", "D2-D6-4", "D2-D7-5", "D2-E2-1", "D2-F2-2", "D2-G2-3" };
    REQUIRE(actual == expected);
}

