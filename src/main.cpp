#include <iostream>
#include "Board.hpp"
#include "MoveGenerator.hpp"

int main(){
    std::string fen="7/5r11/2BGRG1b11/5r11/1b1b2r33/7/7 b";
    Board b;
    if(!b.loadFEN(fen)){ std::cerr<<"Ungültige FEN\n"; return 1; }
    b.print();
    std::vector<Move> mv;
    MoveGenerator::generate(b,mv);
    std::cout<<"Legal moves ("<<mv.size()<<"):\n";
    for(auto &m:mv) std::cout<<"  "<<MoveGenerator::toString(m)<<"\n";
    return 0;
}
