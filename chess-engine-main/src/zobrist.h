#include <cstdint>
#include "piece.h"

struct Zobrist {
    //[color][piece][square]
    //color: 0-white 1-black, piece: 0-pawn 1-knight 2-bishop 3-rook 4-queen 5-king
    //square: i*8 + j
    static uint64_t piece[2][6][64];
    //who is going to move white or black
    static uint64_t who;
    //castling rights: black: queen-side or king-side | white: qs or ks --- 2^4=16
    static uint64_t castle[16];
    //enpassant file: 0 to 7, we do not need the 9 values as we are going to use if en-passant exists
    static uint64_t ep_file[8];

    static void init(uint64_t seed = 88172645463325252ull);
    static int square_index(int i, int j) {return 8*(7-i) + j;} //a1 is 0,0 | h1 is 7,7
    static int piece_index(piece_type t){
        if(t == piece_type::pawn){
            return 0;
        }
        if(t == piece_type::knight){
            return 1;
        }
        if(t == piece_type::bishop){
            return 2;
        }
        if(t == piece_type::rook){
            return 3;
        }
        if(t == piece_type::queen){
            return 4;
        }
        if(t == piece_type::king){
            return 5;
        }
        else{
            return -1;
        }
        
    }

};