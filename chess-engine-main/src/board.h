#ifndef BOARD_H
#define BOARD_H
#include <iostream>
#include "piece.h"
#include <array>
#include <cstdint>

struct coord;
struct rook_t; 
struct knight_t;
struct bishop_t;
struct queen_t;
struct king_t;
struct pawn_t;

struct UndoInfo {
    piece_t* mover = nullptr;
    coord from;
    coord to;
    piece_t* captured = nullptr;
    coord captured_pos;
    bool was_promotion = false; 
    piece_type promoted_type = piece_type::none;
    bool was_castle = false;
    coord rook_from;
    coord rook_to;
    piece_t* rook_piece = nullptr;
    bool mover_was_alive = true;
    bool rook_was_moved = false;
    bool mover_was_moved = false;
    Move prev_lastmove = Move({-1, -1}, {-1, -1});
    //for zobrist hashing
    uint64_t prev_hash = 0;
    uint8_t prev_castle_rights = 0;
    int prev_ep_file = -1;
    bool prev_white_to_move = true;
};

struct board_t{
    piece_t* board[8][8];
    Move lastmove = Move({-1, -1}, {-1, -1}); // last move played by the opponent, used for en passant
    std::array<std::array<int, 6>, 2> counts; // number of pieces left on board for each piece type {{BP, BN, BB, BR, BQ, BK}, {WP, WN, WB, WR, WQ, WK}}

    // for zobrist hashing
    u_int64_t hash = 0;
    bool white_to_move = true;
    //castling rights: 1-wks; 2-wqs; 4-bks; 8-bqs
    uint8_t castle_rights = 0b1111;
    int ep_file = -1;

    // White pieces
    rook_t whiteRooks[2]   = { rook_t(coord(7,0),true), rook_t(coord(7,7),true) };
    knight_t whiteKnights[2] = { knight_t(coord(7,1),true), knight_t(coord(7,6),true) };
    bishop_t whiteBishops[2] = { bishop_t(coord(7,2),true), bishop_t(coord(7,5),true) };
    queen_t whiteQueen[1]   = { queen_t(coord(7,3),true) };
    king_t whiteKing[1]     = { king_t(coord(7,4),true) };
    pawn_t whitePawns[8]    = {
        pawn_t(coord(6,0),true), pawn_t(coord(6,1),true), pawn_t(coord(6,2),true), pawn_t(coord(6,3),true),
        pawn_t(coord(6,4),true), pawn_t(coord(6,5),true), pawn_t(coord(6,6),true), pawn_t(coord(6,7),true)
    };

    // Black pieces
    rook_t blackRooks[2]   = { rook_t(coord(0,0),false), rook_t(coord(0,7),false) };
    knight_t blackKnights[2] = { knight_t(coord(0,1),false), knight_t(coord(0,6),false) };
    bishop_t blackBishops[2] = { bishop_t(coord(0,2),false), bishop_t(coord(0,5),false) };
    queen_t blackQueen[1]   = { queen_t(coord(0,3),false) };
    king_t blackKing[1]     = { king_t(coord(0,4),false) };
    pawn_t blackPawns[8]    = {
        pawn_t(coord(1,0),false), pawn_t(coord(1,1),false), pawn_t(coord(1,2),false), pawn_t(coord(1,3),false),
        pawn_t(coord(1,4),false), pawn_t(coord(1,5),false), pawn_t(coord(1,6),false), pawn_t(coord(1,7),false)
    };

    //Promotion pieces 

    //black pieces 
    knight_t blackKnightsPromotion[8] = {  knight_t(coord(0,0),false),knight_t(coord(0,1),false),knight_t(coord(0,2),false), knight_t(coord(0,3),false),  knight_t(coord(0,4),false),  knight_t(coord(0,5),false), knight_t(coord(0,6),false), knight_t(coord(0,7),false) };
    bishop_t blackBishopsPromotion[8] = {  bishop_t(coord(0,0),false),bishop_t(coord(0,1),false),bishop_t(coord(0,2),false), bishop_t(coord(0,3),false),  bishop_t(coord(0,4),false),  bishop_t(coord(0,5),false), bishop_t(coord(0,6),false), bishop_t(coord(0,7),false) };
    queen_t blackQueensPromotion[8]   = {  queen_t(coord(0,0),false), queen_t(coord(0,1),false), queen_t(coord(0,2),false), queen_t(coord(0,3),false), queen_t(coord(0,4),false), queen_t(coord(0,5),false), queen_t(coord(0,6),false), queen_t(coord(0,7),false) };
    rook_t blackRooksPromotion[8]     = {  rook_t(coord(0,0),false),   rook_t(coord(0,1),false),   rook_t(coord(0,2),false),   rook_t(coord(0,3),false),    rook_t(coord(0,4),false),    rook_t(coord(0,5),false),   rook_t(coord(0,6),false),   rook_t(coord(0,7),false) };

    //white pieces
    knight_t whiteKnightsPromotion[8] = {  knight_t(coord(7,0),true),knight_t(coord(7,1),true),knight_t(coord(7,2),true), knight_t(coord(7,3),true),  knight_t(coord(7,4),true),  knight_t(coord(7,5),true), knight_t(coord(7,6),true), knight_t(coord(7,7),true) };
    bishop_t whiteBishopsPromotion[8] = {  bishop_t(coord(7,0),true),bishop_t(coord(7,1),true),bishop_t(coord(7,2),true), bishop_t(coord(7,3),true), bishop_t(coord(7,4),true),  bishop_t(coord(7,5),true), bishop_t(coord(7,6),true), bishop_t(coord(7,7),true) };
    queen_t whiteQueensPromotion[8]   = {  queen_t(coord(7,0),true), queen_t(coord(7,1),true), queen_t(coord(7,2),true), queen_t(coord(7,3),true), queen_t(coord(7,3),true), queen_t(coord(7,5),true), queen_t(coord(7,6),true), queen_t(coord(7,7),true) };
    rook_t whiteRooksPromotion[8]     = {  rook_t(coord(7,0),true),   rook_t(coord(7,1),true),   rook_t(coord(7,2),true),   rook_t(coord(7,3),true),    rook_t(coord(7,4),true),    rook_t(coord(7,5),true), rook_t(coord(7,6),true),   rook_t(coord(7,7),true) };

    board_t();
    void update_board(coord prev, coord next); 
    std::vector<coord> possible_moves(std::vector<coord> legal_moves, bool is_white, piece_t* piece=NULL );
    std::vector<Move> all_possible_moves(bool is_white);
    void promote(std::string new_piece, coord new_place);
    piece_t* get_piece_at(const coord& c) const {return board[c.i][c.j];}
    UndoInfo make_move(const Move &m);
    bool is_square_attacked(const coord &square, bool by_white);
    void undo_move(const struct UndoInfo &u);
    coord position_king(bool is_white);
    std::vector<Move> castling_moves(bool is_white);
    bool is_king_in_check(bool is_white);
    int white_promotions_count = 0; //need this to keep track of which promotion piece to use next
    int black_promotions_count = 0;
    void recompute_hash(); 
}; 

#endif
