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
    int us = int(side), them = 1-us;
    uint64_t fromM = 1ULL<<mv.from, toM = 1ULL<<mv.to;

    if (mv.splitCount==0) {
        if (!(guardBB[us]&fromM)) return false;
        if ((guardBB[us]|stackBB[us])&toM) return false;
        guardBB[us] ^= fromM;
        guardBB[us] |= toM;
        occAll ^= fromM; occAll |= toM;
    } else {
        int srcH = height[mv.from], destH = height[mv.to];
        int newH = mv.splitCount;
        int moveCount = newH - destH;
        if (srcH<=0 || moveCount<=0 || moveCount>srcH) return false;
        // remove from source
        if (moveCount==srcH) {
            stackBB[us] &= ~fromM;
            height[mv.from] = 0;
            occAll &= ~fromM;
        } else {
            height[mv.from] = srcH - moveCount;
        }
        // capture guard
        if (guardBB[them]&toM) {
            guardBB[them] &= ~toM;
            occAll       &= ~toM;
        }
        // capture stack
        if (stackBB[them]&toM) {
            stackBB[them] &= ~toM;
            height[mv.to] = 0;
            occAll       &= ~toM;
        }
        // land
        if (stackBB[us]&toM) {
            height[mv.to] = newH;
        } else {
            stackBB[us] |= toM;
            height[mv.to] = newH;
            occAll |= toM;
        }
    }
    side = (side==Color::Red?Color::Blue:Color::Red);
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
