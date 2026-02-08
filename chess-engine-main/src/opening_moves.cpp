#include "opening_moves.h"
#include "opening_book.h"
#include "opening_moves.h"
#include "opening_book.h"
#include <algorithm>
#include <cstdint>



bool get_opening_book_move(const board_t& board, Move& out_move) {
    const uint64_t key = polyglot_key(board);
    // returns a pointer in O(logn) of the first entry with e.key >= key 
    const BookEntry* begin = std::lower_bound( OPENING_BOOK, OPENING_BOOK + OPENING_BOOK_SIZE, key, [](const BookEntry& e, uint64_t k) { return e.key < k; });
    if (begin == OPENING_BOOK + OPENING_BOOK_SIZE || begin->key != key) {
        return false; // no entries for this position
    }
    // returns a pointer to the first entry with e.key > key  
    const BookEntry* end = std::upper_bound(begin, OPENING_BOOK + OPENING_BOOK_SIZE, key,[](uint64_t k, const BookEntry& e) { return k < e.key; });
    const BookEntry* best = begin;
    for (auto it = begin + 1; it != end; ++it) {
        if (it->weight > best->weight) best = it;
    }

    // Decode polyglot move to your engine Move
    out_move = polyglot_to_move(board, best->move);
    return true;
}

Move polyglot_to_move(const board_t& board, uint16_t polyglot_move) {
    PolyglotmoveDecoded d = decode_polyglot(polyglot_move);
    coord from = polyglot_to_coord(d.from_rank, d.from_file);
    coord to   = polyglot_to_coord(d.to_rank, d.to_file);
    Move m(from, to);
    m.promoted_to = polyglot_promo_piece(d.promo);
    // Castling  ( have to review this )
    piece_t* mover = board.get_piece_at(from);
    if (mover && mover->get_type() == piece_type::king && d.promo == 0) {
        // White king from e1 (i=7, j=4)
        if (from.i == 7 && from.j == 4) {
            if (to.i == 7 && to.j == 7) m.to = coord(7, 6); // e1h1 -> e1g1
            if (to.i == 7 && to.j == 0) m.to = coord(7, 2); // e1a1 -> e1c1
        }
        // Black king from e8 (i=0, j=4)
        if (from.i == 0 && from.j == 4) {
            if (to.i == 0 && to.j == 7) m.to = coord(0, 6); // e8h8 -> e8g8
            if (to.i == 0 && to.j == 0) m.to = coord(0, 2); // e8a8 -> e8c8
        }
    }

    return m;
}
