#ifndef PIECE_H
#define PIECE_H
#include <vector>

class board_t;   

enum class piece_type{pawn, knight, king, rook, bishop, queen, none};

struct coord {
    int i;
    int j;

    coord(int i, int j);
    coord();
};

struct Move{
    coord from;
    coord to;
    piece_type promoted_to = piece_type::none; // by default, a move does not induce a promotion 

    Move() = default;
    Move(const coord &from, const coord &to, piece_type p = piece_type::none) : from(from), to(to), promoted_to(p) {} // if any promotion happened, the default value none gets overriden 
};

struct piece_t {
    struct coord position;
    bool color; // True white, False black
    bool alive;
    piece_type type;

    piece_t(coord position, bool color, piece_type type);
    virtual std::vector<Move> get_legal_moves(board_t* board) = 0; // each piece must implement

    //accessors & mutators
    virtual coord get_position() const;
    virtual bool get_color() const;
    virtual piece_type get_type() const;
    virtual bool get_alive() const;
    virtual void set_position(coord position);
    virtual void set_alive(bool alive);
};

// inherited game pieces, structs stay empty
struct pawn_t : piece_t {
    pawn_t(coord position, bool color);
    std::vector<Move> get_legal_moves(board_t* board) override;
};

struct knight_t : piece_t {
    knight_t(coord position, bool color);
    std::vector<Move> get_legal_moves(board_t* board) override;
};

struct bishop_t : piece_t {
    bishop_t(coord position, bool color);
    std::vector<Move> get_legal_moves(board_t* board) override;
};

struct rook_t : piece_t {
    bool moved; //check whether it moved or not to check castling
    rook_t(coord position, bool color);
    std::vector<Move> get_legal_moves(board_t* board) override;
    bool has_moved() {return moved;}
    void set_moved(bool v){moved = v;}
};

struct queen_t : piece_t {
    queen_t(coord position, bool color);
    std::vector<Move> get_legal_moves(board_t* board) override;
};

struct king_t : piece_t {
    bool moved; //check whether it moved or not to check castling
    king_t(coord position, bool color);
    std::vector<Move> get_legal_moves(board_t* board) override;
    bool has_moved() {return moved;}
    void set_moved(bool v){moved = v;}
};

#endif

