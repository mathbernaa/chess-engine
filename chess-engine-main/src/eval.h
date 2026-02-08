#ifndef EVAL_H
#define EVAL_H
#include "board.h"

// evaluation function returns integer,
// positive if white advantage, negative if black advantage.

// piece values
namespace values {
    constexpr int PAWN = 100;
    constexpr int KNIGHT = 320;
    constexpr int BISHOP = 330;
    constexpr int ROOK = 500;
    constexpr int QUEEN = 900;
    constexpr int KING = 20000;
}

// piece phase values
namespace phase {
    constexpr int PAWN = 0;
    constexpr int KNIGHT = 1;
    constexpr int BISHOP = 1;
    constexpr int ROOK = 2;
    constexpr int QUEEN = 4;
}

// passed pawn scores
namespace pawn_struct {
    constexpr int PASSED_MG[6] = {0, 5, 10, 20, 35, 60};
    constexpr int PASSED_EG[6] = {0, 10, 20, 40, 80, 140};
    constexpr int DOUBLED_MG = 20;
    constexpr int DOUBLED_EG = 5;
    constexpr int ISO_MG = 15;
    constexpr int ISO_EG = 5;
}

// piece square tables
namespace tables {

    constexpr std::array<std::array<int, 8>, 8> PAWN = {{
        {{0,  0,  0,  0,  0,  0,  0,  0}},  
        {{50, 50, 50, 50, 50, 50, 50, 50}},
        {{10, 10, 20, 30, 30, 20, 10, 10}},
        {{5,  5,  10, 25, 25, 10, 5,  5}},  
        {{0,  0,  0,  20, 20, 0,  0,  0}},
        {{5, -5, -10, 0,  0, -10,-5,  5}},
        {{5,  10, 10,-20,-20, 10, 10, 5}},
        {{0,  0,  0,  0,  0,  0,  0,  0}},
    }};

    constexpr std::array<std::array<int, 8>, 8> KNIGHT = {{
        {{-50,-40,-30,-30,-30,-30,-40,-50}},  
        {{-40,-20, 0,  0,  0,  0, -20,-40}},
        {{-30, 0,  10, 15, 15, 10, 0, -30}},
        {{-30, 5,  15, 20, 20, 15, 5, -30}},  
        {{-30, 0,  15, 20, 20, 15, 0, -30}},
        {{-30, 5,  10, 15, 15, 10, 5, -30}},
        {{-40,-20, 0,  5,  5,  0, -20,-40}},
        {{-50,-40,-30,-30,-30,-30,-40,-50}},
    }};

    constexpr std::array<std::array<int, 8>, 8> BISHOP = {{
        {{-20,-10,-10,-10,-10,-10,-10,-20}},  
        {{-10, 0,  0,  0,  0,  0,  0, -10}},
        {{-10, 0,  5,  10, 10, 5,  0, -10}},
        {{-10, 5,  5,  10, 10, 5,  5, -10}},  
        {{-10, 0,  10, 10, 10, 10, 0, -10}},
        {{-10, 10, 10, 10, 10, 10, 10,-10}},
        {{-10, 5,  0,  0,  0,  0,  5, -10}},
        {{-20,-10,-10,-10,-10,-10,-10,-20}},    
    }};

    constexpr std::array<std::array<int, 8>, 8> ROOK = {{
        {{ 0,  0,  0,  0,  0,  0,  0,  0}},  
        {{ 5,  10, 10, 10, 10, 10, 10, 5}},
        {{-5,  0,  0,  0,  0,  0,  0, -5}},
        {{-5,  0,  0,  0,  0,  0,  0, -5}},  
        {{-5,  0,  0,  0,  0,  0,  0, -5}},
        {{-5,  0,  0,  0,  0,  0,  0, -5}},
        {{-5,  0,  0,  0,  0,  0,  0, -5}},
        {{ 0,  0,  0,  5,  5,  0,  0,  0}},
    }};

    constexpr std::array<std::array<int, 8>, 8> QUEEN = {{
        {{-20,-10,-10,-5,-5,-10,-10,-20}},  
        {{-10, 0,  0,  0, 0, 0,  0, -10}},
        {{-10, 0,  5,  5, 5, 5,  0, -10}},
        {{-5,  0,  5,  5, 5, 5,  0, -5}},  
        {{ 0,  0,  5,  5, 5, 5,  0, -5}},
        {{-10, 5,  5,  5, 5, 5,  0, -10}},
        {{-10, 0,  5,  0, 0, 0,  0, -10}},
        {{-20,-10,-10,-5,-5,-10,-10,-20}},
    }};

    constexpr std::array<std::array<int, 8>, 8> KING_MIDDLE = {{
        {{-30,-40,-40,-50,-50,-40,-40,-30}},  
        {{-30,-40,-40,-50,-50,-40,-40,-30}},
        {{-30,-40,-40,-50,-50,-40,-40,-30}},
        {{-30,-40,-40,-50,-50,-40,-40,-30}},  
        {{-20,-30,-30,-40,-40,-30,-30,-20}},
        {{-10,-20,-20,-20,-20,-20,-20,-10}},
        {{ 20, 20, 0,  0,  0,  0,  20, 20}},
        {{ 20, 30, 10, 0,  0,  10, 30, 20}},
    }};

    constexpr std::array<std::array<int, 8>, 8> KING_END = {{
        {{-50,-40,-30,-20,-20,-30,-40,-50}},  
        {{-30,-20,-10,  0,  0,-10,-20,-30}},
        {{-30,-10, 20, 30, 30, 20,-10,-30}},
        {{-30,-10, 30, 40, 40, 30,-10,-30}},  
        {{-30,-10, 30, 40, 40, 30,-10,-30}},
        {{-30,-10, 20, 30, 30, 20,-10,-30}},
        {{-30,-30, 0,  0,  0,  0, -30,-30}},
        {{-50,-30,-30,-30,-30,-30,-30,-50}},
    }};

}

int evaluate(board_t* board);
bool is_passed_pawn(coord pos, board_t* board, bool color);

#endif