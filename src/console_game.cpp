// src/console_game.cpp
#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include "Board.hpp"
#include "MoveGenerator.hpp"
#include "ai/RandomAI.hpp"
#include "ai/AlphaBetaAI.hpp"

static std::string readMove() {
    std::string mv;
    std::cout << "Dein Zug (z.B. A1-B1 oder q zum Aufgabe): ";
    std::getline(std::cin, mv);
    return mv;
}

int main() {
    // 1) Modus wählen
    std::cout << "Modus wählen:\n"
              << "  1) PvP\n"
              << "  2) PvE\n"
              << "  3) AIvAI\n"
              << "Eingabe: ";
    int mode; 
    std::cin >> mode;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    bool humanRed = true;
    std::unique_ptr<ai::AI> aiRed, aiBlue;

    if (mode == 2) {
        // PvE: KI-Typ und Seite wählen
        std::cout << "KI auswählen:\n"
                  << "  1) Random\n"
                  << "  2) AlphaBeta\n"
                  << "Eingabe: ";
        int ki; 
        std::cin >> ki;
        std::cout << "Spieler spielt als (1=Rot, 2=Blau): ";
        int c; 
        std::cin >> c;
        humanRed = (c == 1);

        // KI auf der anderen Seite platzieren
        if (ki == 1) {
            if (humanRed) aiBlue = std::make_unique<ai::RandomAI>();
            else          aiRed  = std::make_unique<ai::RandomAI>();
        } else {
            if (humanRed) aiBlue = std::make_unique<ai::AlphaBetaAI>(4);
            else          aiRed  = std::make_unique<ai::AlphaBetaAI>(4);
        }
    }
    else if (mode == 3) {
        // AIvAI: beide Tiefen abfragen
        int dr, db;
        std::cout << "Depth Red AlphaBeta (0=Random): "; std::cin >> dr;
        std::cout << "Depth Blue AlphaBeta (0=Random): "; std::cin >> db;
        if (dr == 0) aiRed  = std::make_unique<ai::RandomAI>();
        else         aiRed  = std::make_unique<ai::AlphaBetaAI>(dr);
        if (db == 0) aiBlue = std::make_unique<ai::RandomAI>();
        else         aiBlue = std::make_unique<ai::AlphaBetaAI>(db);
    }

    // 2) Board initialisieren
    Board board;
    std::string startFEN = "r1r11RG1r1r1/2r11r12/3r13/7/3b13/2b11b12/b1b11BG1b1b1 r";
    board.loadFEN(startFEN);

    // 3) Spielschleife
    while (!board.isGameOver()) {
        board.print();

        // Anzeige, wer am Zug ist
        auto side = board.sideToMove();
        std::cout << "Am Zug: " << (side == Color::Red ? "Rot\n" : "Blau\n");

        // Prüfen, ob menschlicher Zug
        bool humanTurn = (mode == 1)  // PvP
                      || (mode == 2 && ((side == Color::Red) == humanRed));  // PvE

        if (humanTurn) {
            // menschlicher Zug
            std::string input;
            Move mv;
            bool ok = false;
            do {
                input = readMove();
                if (input == "q") return 0;
                ok = MoveGenerator::parse(input, mv) && board.makeMove(mv);
                if (!ok) std::cout << "Ungültiger Zug, bitte nochmal.\n";
            } while (!ok);
        } else {
            // AI-Zug
            Move aiMv;
            if (side == Color::Red)  aiMv = aiRed  ? aiRed->chooseMove(board, side)  : Move{};
            else                      aiMv = aiBlue ? aiBlue->chooseMove(board, side) : Move{};

            if (aiMv.from >= 0) {
                std::cout << "AI (" << (side == Color::Red ? "Rot" : "Blau")
                          << ") spielt Zug " 
                          << MoveGenerator::toString(aiMv) << "\n";
                board.makeMove(aiMv);
            } else {
                std::cout << "AI kann nicht ziehen.\n";
                break;
            }
        }
    }

    // Spielende
    board.print();
    auto win = board.winner();
    if (win == Color::None) std::cout << "Unentschieden.\n";
    else std::cout << (win == Color::Red ? "Rot" : "Blau") << " hat gewonnen!\n";

    return 0;
}
