#include <iostream>
#include "Board.hpp"
#include "MoveGenerator.hpp"

int main(){
    std::string fen="3RG3/7/3r53/7/3b43/7/3BG3 b";
    Board b;
    if(!b.loadFEN(fen)){ std::cerr<<"Ungültige FEN\n"; return 1; }
    b.print();
    std::vector<Move> mv;
    MoveGenerator::generate(b,mv);
    std::cout<<"Legal moves ("<<mv.size()<<"):\n";
    for(auto &m:mv) std::cout<<"  "<<MoveGenerator::toString(m)<<"\n";
    return 0;
}
