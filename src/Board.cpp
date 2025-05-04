#include "Board.hpp"
#include <iostream>
#include <sstream>
#include <cctype>

Board::Board() {
    height.fill(0);
    guardBB[0] = guardBB[1] = 0;
    stackBB[0] = stackBB[1] = 0;
    occAll = 0;
    side = Color::Red;
}

bool Board::loadFEN(const std::string& fen) {
    std::istringstream in(fen);
    std::string rows, sideStr;
    if (!(in >> rows >> sideStr)) return false;

    height.fill(0);
    guardBB[0] = guardBB[1] = 0;
    stackBB[0] = stackBB[1] = 0;
    occAll = 0;

    int rank = 6;
    size_t pos = 0;
    while (true) {
        auto slash = rows.find('/', pos);
        std::string row = (slash==std::string::npos)
                        ? rows.substr(pos)
                        : rows.substr(pos, slash-pos);
        if (!parsePieceRow(row, rank--)) return false;
        if (slash==std::string::npos) break;
        pos = slash+1;
        if (rank<0) return false;
    }
    if (rank!=-1) return false;

    if      (sideStr=="r") side = Color::Red;
    else if (sideStr=="b") side = Color::Blue;
    else                   return false;
    return true;
}

bool Board::parsePieceRow(const std::string& row, int rank) {
    int file = 0;
    for (size_t i = 0; i < row.size(); ++i) {
        char c = row[i];
        if (std::isdigit(c)) {
            file += c - '0';
        } else {
            if (file>=7) return false;
            int sq = rank*7 + file;
            if ((c=='r'||c=='b') && i+1<row.size() && std::isdigit(row[i+1])) {
                height[sq] = row[++i] - '0';
                int col = (c=='r'?0:1);
                stackBB[col] |= (1ULL<<sq);
                occAll      |= (1ULL<<sq);
            }
            else if ((c=='R'||c=='B') && i+1<row.size() && row[i+1]=='G') {
                int col = (c=='R'?0:1);
                guardBB[col] |= (1ULL<<sq);
                occAll       |= (1ULL<<sq);
                height[sq]   = 255;
                ++i;
            }
            else return false;
            ++file;
        }
    }
    return (file==7);
}

void Board::print() const {
    for (int r = 6; r >= 0; --r) {
        std::cout << (r+1) << " ";
        for (int f = 0; f < 7; ++f) {
            int sq = r*7 + f;
            uint64_t m = 1ULL<<sq;
            if (guardBB[0]&m)      std::cout<<"RG ";
            else if (guardBB[1]&m) std::cout<<"BG ";
            else if (height[sq]>0) {
                bool isRed = bool(stackBB[0]&m);
                std::cout<<(isRed?'r':'b')<<int(height[sq])<<" ";
            }
            else std::cout<<"-- ";
        }
        std::cout<<"\n";
    }
    std::cout<<"   A  B  C  D  E  F  G\n\n";
}

bool Board::makeMove(const Move& mv) {
    int us   = int(side);
    int them = 1 - us;
    int from = mv.from;
    int to   = mv.to;
    uint64_t fromM = 1ULL << from;
    uint64_t toM   = 1ULL << to;

    // 0) Log Versuch
    std::cerr << "[makeMove] Versuch: from=" << char('A'+from%7) << char('1'+from/7)
              << " to="   << char('A'+to  %7) << char('1'+to  /7)
              << " split="<< int(mv.splitCount) << " side=" << (us==0?"R":"B") << "\n";

    // --- 1) Guard‑Move ---
    if (mv.splitCount == 0) {
        if (!(guardBB[us] & fromM)) {
            std::cerr<<" [makeMove] FAIL: Keine eigene Guard auf Quelle\n";
            return false;
        }
        // darf nicht auf eigenen Stein ziehen
        if ((guardBB[us] | stackBB[us]) & toM) {
            std::cerr<<" [makeMove] FAIL: Ziel belegt (Guard/Stack own)\n";
            return false;
        }

        // --- NEU: Capture des Gegners auf dem Zielfeld ---
        if (guardBB[them] & toM) {
            guardBB[them] &= ~toM;
            occAll       &= ~toM;
            std::cerr<<" [makeMove] Capture: gegnerische Guard entfernt\n";
        }
        if (stackBB[them] & toM) {
            stackBB[them] &= ~toM;
            height[to]    = 0;
            occAll        &= ~toM;
            std::cerr<<" [makeMove] Capture: gegnerischer Stack entfernt\n";
        }

        // Guard umsetzen
        guardBB[us] ^= fromM;
        guardBB[us] |= toM;
        occAll     ^= fromM;
        occAll     |= toM;
    }
    // --- 2) Stack-Move ---
    else {
        int srcH   = height[from];
        int destH  = height[to];
        int moved  = mv.splitCount;

        if (srcH <= 0) {
            std::cerr<<" [makeMove] FAIL: Kein Stack auf Quellfeld\n";
            return false;
        }
        if (moved <= 0 || moved > srcH) {
            std::cerr<<" [makeMove] FAIL: moved="<<moved<<" nicht in [1.."<<srcH<<"]\n";
            return false;
        }

        // Quelle reduzieren
        if (moved == srcH) {
            stackBB[us]    &= ~fromM;
            height[from]   = 0;
            occAll         &= ~fromM;
        } else {
            height[from]   = srcH - moved;
        }

        // Capture-Phase
        bool capturedEnemyStack = false;
        if (guardBB[them] & toM) {
            guardBB[them] &= ~toM;
            occAll       &= ~toM;
            std::cerr<<" [makeMove] Capture: Guard gefangen\n";
        }
        if (stackBB[them] & toM) {
            stackBB[them] &= ~toM;
            height[to]    = 0;
            occAll        &= ~toM;
            capturedEnemyStack = true;
            std::cerr<<" [makeMove] Capture: Stack gefangen\n";
        }

        // Landung
        int finalH;
        if (capturedEnemyStack) {
            finalH = moved;
            std::cerr<<" [makeMove] Gegnerstack gefangen, finalH="<<finalH<<"\n";
        }
        else if (stackBB[us] & toM) {
            finalH = destH + moved;
            std::cerr<<" [makeMove] SameColor-Stack, destH="<<destH
                     <<", moved="<<moved<<", finalH="<<finalH<<"\n";
        }
        else {
            finalH = moved;
            std::cerr<<" [makeMove] Leerfeld, moved="<<moved<<"\n";
        }

        if (stackBB[us] & toM) {
            height[to] = finalH;
        } else {
            stackBB[us] |= toM;
            height[to]   = finalH;
            occAll      |= toM;
        }
    }

    // 3) Seitenwechsel
    side = (side == Color::Red ? Color::Blue : Color::Red);
    std::cerr<<" [makeMove] SUCCESS: Seitenwechsel, neue Seite="
             << (side==Color::Red?"R":"B") <<"\n";
    return true;
}




bool Board::isGameOver() const {
    return (guardBB[0]==0 || guardBB[1]==0);
}

Color Board::winner() const {
    if (guardBB[0]==0 && guardBB[1]!=0) return Color::Blue;
    if (guardBB[1]==0 && guardBB[0]!=0) return Color::Red;
    return Color::None;
}


std::string Board::toFEN() const {
    std::ostringstream out;
    // 7 Reihen von oben (rank=6) nach unten (rank=0)
    for(int rank=6; rank>=0; --rank) {
        int empty=0;
        for(int file=0; file<7; ++file) {
            int sq = rank*7 + file;
            uint64_t mask = 1ULL<<sq;
            bool gR = guardBB[0]&mask;
            bool gB = guardBB[1]&mask;
            bool sR = stackBB[0]&mask;
            bool sB = stackBB[1]&mask;
            if(!gR && !gB && !sR && !sB) {
                ++empty;
            } else {
                if(empty>0) { out << empty; empty=0; }
                if(gR)      out<<"RG";
                else if(gB) out<<"BG";
                else if(sR) out<<'r'<< int(height[sq]);
                else if(sB) out<<'b'<< int(height[sq]);
            }
        }
        if(empty>0) out<<empty;
        if(rank>0)  out<<'/';
    }
    out<<' '<<(side==Color::Red?'r':'b');
    return out.str();
}