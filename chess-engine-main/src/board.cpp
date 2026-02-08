#include <iostream>
#include <typeinfo>
#include "board.h"
#include "zobrist.h"

//ensuring we initialize the zobrist table once
static void ensure_zobrist_init(){
    static bool inited = false;
    if(!inited){
        Zobrist::init();
        inited = true;
    }
}

board_t::board_t(){
    ensure_zobrist_init();
    // First, initialize all board positions to nullptr
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            board[i][j] = nullptr;
        }
    }
    // white pieces
    board[7][0] = &whiteRooks[0];  board[7][7] = &whiteRooks[1];
    board[7][1] = &whiteKnights[0]; board[7][6] = &whiteKnights[1];
    board[7][2] = &whiteBishops[0]; board[7][5] = &whiteBishops[1];
    board[7][3] = &whiteQueen[0];   board[7][4] = &whiteKing[0];
    for (int x = 0; x < 8; ++x){
       board[6][x] = &whitePawns[x];}
    // black pieces
    board[0][0] = &blackRooks[0];  board[0][7] = &blackRooks[1];
    board[0][1] = &blackKnights[0]; board[0][6] = &blackKnights[1];
    board[0][2] = &blackBishops[0]; board[0][5] = &blackBishops[1];
    board[0][3] = &blackQueen[0];   board[0][4] = &blackKing[0];
    for (int x = 0; x < 8; ++x){
        board[1][x] = &blackPawns[x];
    }
    // intialise count array
    counts = {{ {{ 8, 2, 2, 2, 1, 1 }}, {{ 8, 2, 2, 2, 1, 1 }} }};
    //initial game-state
    white_to_move = true;
    castle_rights = 0b1111;
    ep_file = -1;
    recompute_hash();
}

void board_t::update_board(coord prev, coord next){
    piece_t* p = board[prev.i][prev.j]; 
    if (!p) return; // if no piece at oldX oldY 

    // checking for en passant move
    if (p->type == piece_type::pawn){
        if (p->color == true && prev.i == 3){ // checking if white pawn at correct row
            if (next.i == 2 && next.j == prev.j-1 && board[next.i][next.j] == nullptr){ // white en passant diag left
                piece_t* cap = board[prev.i][next.j];
                if (cap && cap->get_type() == piece_type::pawn && cap->get_color() != p->get_color()) {
                    cap->set_alive(false);
                    board[prev.i][next.j] = nullptr;
                    counts[cap->get_color()][0]--;
                }
            }
            if (next.i == 2 && next.j == prev.j+1 && board[next.i][next.j] == nullptr){ // white en passant diag right
                piece_t* cap = board[prev.i][next.j];
                if (cap && cap->get_type() == piece_type::pawn && cap->get_color() != p->get_color()) {
                    cap->set_alive(false);
                    board[prev.i][next.j] = nullptr;
                    counts[cap->get_color()][0]--;
                }
            }
        }
        else if (p->color == false && prev.i == 4){ // checking if black pawn at correct row
            if (next.i == 5 && next.j == prev.j-1 && board[next.i][next.j] == nullptr){ // black en passant diag right
                piece_t* cap = board[prev.i][next.j];
                if (cap && cap->get_type() == piece_type::pawn && cap->get_color() != p->get_color()) {
                    cap->set_alive(false);
                    board[prev.i][next.j] = nullptr;
                    counts[cap->get_color()][0]--;
                }
            }
            if (next.i == 5 && next.j == prev.j+1 && board[next.i][next.j] == nullptr){ // black en passant diag left
                piece_t* cap = board[prev.i][next.j];
                if (cap && cap->get_type() == piece_type::pawn && cap->get_color() != p->get_color()) {
                    cap->set_alive(false);
                    board[prev.i][next.j] = nullptr;
                    counts[cap->get_color()][0]--;
                }
            }
        }
    }

    // updating counts
    if (board[next.i][next.j] != nullptr){
        switch (board[next.i][next.j]->get_type())
        {
        case piece_type::pawn:
            counts[board[next.i][next.j]->get_color()][0]--;
            break;
        case piece_type::knight:
            counts[board[next.i][next.j]->get_color()][1]--;
            break;
        case piece_type::bishop:
            counts[board[next.i][next.j]->get_color()][2]--;
            break;
        case piece_type::rook:
            counts[board[next.i][next.j]->get_color()][3]--;
            break;
        case piece_type::queen:
            counts[board[next.i][next.j]->get_color()][4]--;
            break;
        case piece_type::king:
            counts[board[next.i][next.j]->get_color()][5]--;
            break;
        }
    }

    if (board[next.i][next.j] != nullptr) {
        board[next.i][next.j]->set_alive(false);
    }
    board[next.i][next.j] = p; // put the piece in newY then newX 
    board[prev.i][prev.j] = nullptr;// no more piece in nullptr
    p->position.i = next.i; // new position for the piece 
    p->position.j = next.j;

    //std::cout << counts[0][4];
}
inline int piece_index(piece_type t) { //helper function to get index to update counts 
    switch (t) {
        case piece_type::pawn:   return 0;
        case piece_type::knight: return 1;
        case piece_type::bishop: return 2;
        case piece_type::rook:   return 3;
        case piece_type::queen:  return 4;
        case piece_type::king:   return 5;
        default:                 return -1;
    }
}
void board_t::undo_move(const struct UndoInfo &u){
    if (!u.mover) return; // nothing to undo nothing moved
    lastmove = u.prev_lastmove;

    if(u.was_promotion){
        bool piece_color= u.mover->get_color();
        if (board[u.to.i][u.to.j] != nullptr) {
            board[u.to.i][u.to.j]->set_alive(false); // remove the promoted piece from the board
        }
        int &promotion_counter = piece_color ? white_promotions_count : black_promotions_count;
        promotion_counter--; // decrease the promotion counter to remove the last promoted piece
        counts[piece_color][ piece_index(u.promoted_type) ]--; // update counts
        u.mover->set_alive(true); // make alive the pawn that got demoted back
        counts[piece_color][0]++; // update pawn count
    }
    board[u.from.i][u.from.j]= u.mover; //put back the piece where it was 
    board[u.to.i][u.to.j] = nullptr;
    u.mover->set_position(u.from);


    if(u.captured != nullptr){
        board[u.captured_pos.i][u.captured_pos.j] = u.captured; // put back the captured piece 
        u.captured->set_position(u.captured_pos); 
        u.captured->set_alive(true); // alive back captured piece
        // restore counts
        switch (u.captured->get_type())
        {
        case piece_type::pawn:
            counts[u.captured->get_color()][0]++;
            break;
        case piece_type::knight:
            counts[u.captured->get_color()][1]++;
            break;
        case piece_type::bishop:
            counts[u.captured->get_color()][2]++;
            break;
        case piece_type::rook:
            counts[u.captured->get_color()][3]++;
            break;
        case piece_type::queen:
            counts[u.captured->get_color()][4]++;
            break;
        case piece_type::king:
            counts[u.captured->get_color()][5]++;
            break;
        }
    }
    //restoring the state of moved of the king or the rook before the simulation just in case they were the pieces moved
    if (u.mover->get_type() == piece_type::king){
        static_cast<king_t*>(u.mover)->set_moved(u.mover_was_moved);
    }

    else if (u.mover->get_type() == piece_type::rook){
        static_cast<rook_t*>(u.mover)->set_moved(u.mover_was_moved);
    }
    if(u.was_castle && u.rook_piece){
        board[u.rook_from.i][u.rook_from.j]= u.rook_piece; // put back the rook 
        board[u.rook_to.i][u.rook_to.j]= nullptr; // make the square empty where the rook moved 
        static_cast<rook_t*>(u.rook_piece)->set_position(u.rook_from);
        static_cast<rook_t*>(u.rook_piece)->set_moved(u.rook_was_moved);
    }    
    //restoring the state before the simulation of castling
    //retoring the previous zobrist state
    hash = u.prev_hash;
    castle_rights = u.prev_castle_rights;
    ep_file = u.prev_ep_file;
    white_to_move = u.prev_white_to_move;

}

static bool ep_capture_possible(const board_t& board, int file, bool to_move){
    if (file<0 || file >7){return false;}
    const int pawn_row = to_move ? 3 :4; //if white to move then black moved from row 7 to 5 (8-5) =3, otherwise white moved from 2 to 4 (8-4)=4
    if(file >0){
        piece_t* p = board.board[pawn_row][file -1];
        if(p && p->get_type() == piece_type::pawn && p->get_color() != to_move){
            return true;
        }
    }
    if(file <7){
        piece_t* p = board.board[pawn_row][file +1];
        if(p && p->get_type() == piece_type::pawn && p->get_color() != to_move){
            return true;
        }
    }
    return false;
}

UndoInfo board_t::make_move(const Move &m){
    UndoInfo info;

    info.from = m.from;
    info.to = m.to;
    piece_t* mover = board[m.from.i][m.from.j];
    info.mover = mover;
    info.prev_lastmove = lastmove;
    lastmove = m; // updating last move for en passant purposes

    //position state so we can undo the move we can restore it in O(1)
    info.prev_hash = hash;
    info.prev_castle_rights = castle_rights;
    info.prev_ep_file = ep_file;
    info.prev_white_to_move = white_to_move;

    //removing from the hash the components that depend on the state to the game, we will re-add once we update and we obtain the new board after the move is maden
    hash ^= Zobrist::castle[castle_rights];
    if (ep_file >= 0) hash ^= Zobrist::ep_file[ep_file];
    if (!white_to_move) hash ^= Zobrist::who;
    ep_file = -1; 

    if(mover->get_type() == piece_type::king){
        info.mover_was_moved = static_cast<king_t*>(mover)->has_moved();
    }
    else if(mover->get_type() == piece_type::rook){
        info.mover_was_moved = static_cast<rook_t*>(mover)->has_moved();
    } //saving the previous "moved" state of the mover, so we can go back to the original state when we undo the move

    info.captured = board[m.to.i][m.to.j];
    //detecting enpassant before we toucb the board
    const bool is_en_passant = (mover->get_type()==piece_type::pawn && m.to.j != m.from.j && info.captured == nullptr);
    
    //detecting castling
    const bool is_castle = (mover->get_type() == piece_type::king && m.to.i == m.from.i && std::abs(m.to.j-m.from.j)==2);



    const int c = mover->get_color() ? 0 :1;
    const int pi = Zobrist::piece_index(mover->get_type());
    const int from_sq = Zobrist::square_index(m.from.i, m.from.j);
    const int to_sq = Zobrist::square_index(m.to.i, m.to.j);
    hash ^= Zobrist::piece[c][pi][from_sq]; //updating the hash for the piece leaving the square

    //if our piece moved to a square with another piece on it we should eliminate the piece in out hash
    if(info.captured != nullptr){
        const int cc = info.captured->get_color() ? 0 : 1;
        const int cpi = Zobrist::piece_index(info.captured->get_type());
        hash ^= Zobrist::piece[cc][cpi][to_sq];
    }

    

    //dealing en_passant: captured pawn is behind the square of our destin
    if(is_en_passant){
        const int cap_i = mover->get_color() ? (m.to.i + 1) : (m.to.i - 1); 
        const int cap_j = m.to.j; 
        piece_t* ep_pawn = board[cap_i][cap_j];
        if (ep_pawn) {
            const int cap_c  = ep_pawn->get_color() ? 0 : 1;
            const int cap_pi = Zobrist::piece_index(ep_pawn->get_type()); 
            const int cap_sq = Zobrist::square_index(cap_i, cap_j);
            hash ^= Zobrist::piece[cap_c][cap_pi][cap_sq];
        }
    }

    //piece moved arrived at its the position, now the special cases we deal with we just have to deal with other pieecs, or the new type of our piece
    hash ^= Zobrist::piece[c][pi][to_sq];

    //dealing case of castling: we need to update the rook
    if(is_castle){
        const int rook_from_j = (m.to.j > m.from.j) ? 7 : 0;
        const int rook_to_j   = (m.to.j > m.from.j) ? 5 : 3;
        piece_t* rook = board[m.from.i][rook_from_j];
        if (rook) {
            const int rc  = rook->get_color() ? 0: 1;
            const int rpi = Zobrist::piece_index(rook->get_type());
            const int rfrom = Zobrist::square_index(m.from.i, rook_from_j);
            const int rto   = Zobrist::square_index(m.from.i, rook_to_j);
            hash ^= Zobrist::piece[rc][rpi][rfrom];
            hash ^= Zobrist::piece[rc][rpi][rto];
        }
    }


    //handling the case of promotion for zobrist hashing
    if(m.promoted_to != piece_type::none){
        const int promo_id = Zobrist::piece_index(m.promoted_to);
        hash ^= Zobrist::piece[c][pi][to_sq];
        hash ^= Zobrist::piece[c][promo_id][to_sq];
    }

    if(info.captured != nullptr){
        info.captured->set_alive(false); // kill captured piece
        // updating counts
        switch (info.captured->get_type())
        {
        case piece_type::pawn:
            counts[info.captured->get_color()][0]--;
            break;
        case piece_type::knight:
            counts[info.captured->get_color()][1]--;
            break;
        case piece_type::bishop:
            counts[info.captured->get_color()][2]--;
            break;
        case piece_type::rook:
            counts[info.captured->get_color()][3]--;
            break;
        case piece_type::queen:
            counts[info.captured->get_color()][4]--;
            break;
        case piece_type::king:
            counts[info.captured->get_color()][5]--;
            break;
        }
    }
    info.captured_pos = m.to;

    board[m.to.i][m.to.j] = mover;
    board[m.from.i][m.from.j] = nullptr;
    mover->set_position(m.to);


    if(mover->get_type()==piece_type::king){
        static_cast<king_t*>(mover)->set_moved(true);
    }
    else if(mover->get_type()==piece_type::rook){
        static_cast<rook_t*>(mover)->set_moved(true);
    } //if the king or rook move the piece itself lose the rights of castling, so we have to do this here to simulate the moves with the has_moved updated
    //  castling 
    if( mover-> get_type()== piece_type::king && (m.to.i== m.from.i)&& (std::abs(m.to.j - m.from.j) ==2) ){
        info.was_castle = true; 
        if( m.to.j == m.from.j + 2){ //king side 
            info.rook_from = coord{m.from.i, 7};
            info.rook_to   = coord{m.from.i, 5};
        }
        else{                 // queen-side
            info.rook_from = coord{m.from.i, 0};
            info.rook_to   = coord{m.from.i, 3};
        }
        info.rook_piece = board[info.rook_from.i][info.rook_from.j];

        if(info.rook_piece && info.rook_piece->get_type()==piece_type::rook){
            rook_t* rook = static_cast<rook_t*>(info.rook_piece);
            info.rook_was_moved = rook->has_moved();
            board[info.rook_to.i][info.rook_to.j] = info.rook_piece;
            board[info.rook_from.i][info.rook_from.j] = nullptr;
            info.rook_piece->set_position(info.rook_to);
            rook->set_moved(true);
        }
        else{
            info.was_castle = false;
            info.rook_piece = nullptr;
        }
    }
    // en passant
    if( mover-> get_type()== piece_type::pawn){
        if( m.to.j!=m.from.j && info.captured == nullptr){// pawn moved diagonally without capturing a piece so EN PASSANT
            if( mover-> get_color()== true){ // white pawn
                info.captured = board[m.to.i +1][m.to.j]; // the captured piece is just behind the moved pawn
                info.captured-> set_alive(false); // kill captured piece
                counts[false][0]--; // decrease black pawn 
                info.captured_pos = coord{m.to.i +1, m.to.j}; 
                board[m.to.i +1][m.to.j] = nullptr; // remove the captured piece from the board
            } else { // black pawn
                info.captured = board[m.to.i -1][m.to.j]; // the captured piece is just behind the moved pawn
                info.captured-> set_alive(false); // kill captured piece
                counts[true][0]--; // decrease white pawn
                info.captured_pos = coord{m.to.i -1, m.to.j}; 
                board[m.to.i -1][m.to.j] = nullptr; // remove the captured piece from the board
            }
        }
    }
    // promotion
    if(m.promoted_to != piece_type::none){
        info.promoted_type = m.promoted_to;
        bool is_white = mover->get_color();
        int &promotion_counter = is_white ? white_promotions_count : black_promotions_count;
        queen_t*  queen_promotion  = is_white ? whiteQueensPromotion  : blackQueensPromotion; 
        rook_t*   rook_promotion   = is_white ? whiteRooksPromotion   : blackRooksPromotion;
        bishop_t* bishop_promotion = is_white ? whiteBishopsPromotion : blackBishopsPromotion;
        knight_t* knight_promotion = is_white ? whiteKnightsPromotion : blackKnightsPromotion;
        switch (m.promoted_to){
            case piece_type::queen:
                board[m.to.i][m.to.j] -> set_alive(false); // remove the pawn that got promoted
                counts[is_white][0]--; // decrease pawn count
                board[m.to.i][m.to.j] = &queen_promotion[promotion_counter];
                board[m.to.i][m.to.j]-> set_alive(true); // make alive the new queen
                queen_promotion[promotion_counter].set_position(m.to);
                promotion_counter++;
                counts[is_white][4]++; // increase queen count
                break;
            case piece_type::rook:
                board[m.to.i][m.to.j] -> set_alive(false); // remove the pawn that got promoted
                counts[is_white][0]--; // decrease pawn count
                board[m.to.i][m.to.j] = &rook_promotion[promotion_counter];
                rook_promotion[promotion_counter].set_position(m.to);
                board[m.to.i][m.to.j]-> set_alive(true); // make alive the new rook
                promotion_counter++;
                counts[is_white][3]++; // increase rook count
                break;
            case piece_type::bishop:
                board[m.to.i][m.to.j] -> set_alive(false); // remove the pawn that got promoted
                counts[is_white][0]--; // decrease pawn count
                board[m.to.i][m.to.j] = &bishop_promotion[promotion_counter];
                board[m.to.i][m.to.j]-> set_alive(true); // make alive the new bishop
                bishop_promotion[promotion_counter].set_position(m.to);
                promotion_counter++;
                counts[is_white][2]++; // increase bishop count
                break;
            case piece_type::knight:
                board[m.to.i][m.to.j] -> set_alive(false); // remove the pawn that got promoted
                counts[is_white][0]--; // decrease pawn count
                board[m.to.i][m.to.j] = &knight_promotion[promotion_counter];
                knight_promotion[promotion_counter].set_position(m.to);
                board[m.to.i][m.to.j]-> set_alive(true); // make alive the new knight
                promotion_counter++;
                counts[is_white][1]++; // increase knight count
                break;
            default:
                break;
        }
        info.was_promotion = true;
        }

    //update castlign rights accordingly
    //clear rights if king moves
    if (mover->get_type() == piece_type::king) {
        if (mover->get_color()) castle_rights &= ~uint8_t(0b0011); // clearing for white 
        else{castle_rights &= ~uint8_t(0b1100);} // clearing for black
    }
    //clear rights if rook moves
    if(mover->get_type()==piece_type::rook){
        if (mover->get_color()) {
            if (m.from.i == 7 && m.from.j == 7) castle_rights &= ~uint8_t(0b0001); // white king side
            if (m.from.i == 7 && m.from.j == 0) castle_rights &= ~uint8_t(0b0010); // white queen side
        } else {
            if (m.from.i == 0 && m.from.j == 7) castle_rights &= ~uint8_t(0b0100); // black king side 
            if (m.from.i == 0 && m.from.j == 0) castle_rights &= ~uint8_t(0b1000); // black queen side
        }
    }
    //clear rights if a rook is captured on its original square
    if (info.captured && info.captured->get_type() == piece_type::rook) {
        bool cap_white = info.captured->get_color();
        const int ci = info.captured_pos.i;
        const int cj = info.captured_pos.j;
        if (cap_white) {
            if (ci == 7 && cj == 7) castle_rights &= ~uint8_t(0b0001);
            if (ci == 7 && cj == 0) castle_rights &= ~uint8_t(0b0010);
        } else {
            if (ci == 0 && cj == 7) castle_rights &= ~uint8_t(0b0100);
            if (ci == 0 && cj == 0) castle_rights &= ~uint8_t(0b1000);
        }
    }

    //updating en-passant file
    if (mover->get_type() == piece_type::pawn && std::abs(m.to.i - m.from.i) == 2) {
        const int candidate = m.from.j;
        const bool side_to_move = mover->get_color();
        if(ep_capture_possible(*this, candidate, side_to_move)){
            ep_file = candidate;
        }
    }
    
    //change the player that plays
    white_to_move = !white_to_move;
    //changing hash to new state
    if (!white_to_move) hash ^= Zobrist::who;
    hash ^= Zobrist::castle[castle_rights];
    if (ep_file >= 0) hash ^= Zobrist::ep_file[ep_file];

    return info;
}




bool is_in_bounderies(int i, int j){
    return (i >=0 && i <8 && j >=0 && j <8);
}

bool board_t::is_square_attacked(const coord &square, bool by_white) {
    // see if the king is attacked at square sq by pieces of color by_white
    int row= square.i; 
    int column= square.j; 
    // pawn attacks 
    int pawn_dir = by_white ? -1 : 1; // if white then goes up but our board last line is 7 else up
    for (int dc = -1; dc <= 1; dc += 2) { // check both diagonals so dc=-1 or dc=1
        int new_row = row - pawn_dir, new_column = column + dc; // original: new_row = row + pawn_dir (should be fixed?)
        if (is_in_bounderies(new_row, new_column)) {
                piece_t* p = board[new_row][new_column];
                if (p && p->get_color() == by_white) {
                    // check if it's a pawn
                     if(p->get_type()==piece_type::pawn){
                        return true;
                     }
                }
        }
    }
    // knight offset
    static const int knight[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
    for (auto &offset : knight) {//for every offset check 
        int new_row= row+ offset[0]; 
        int new_column= column + offset[1];
        if (is_in_bounderies(new_row, new_column)) {
           piece_t* p = board[new_row][new_column];
           if (p && p->get_color() == by_white) {
                // check if it's a knight
                if(p->get_type()==piece_type::knight){
                        return true;
                     }
            }
        }
    }
    // king adjacency (8 checks)
    for (int move_row = -1; move_row <= 1; ++move_row) for (int move_column = -1; move_column <= 1; ++move_column) {
        if (move_row==0 && move_column ==0) continue;
        int new_row = row + move_row, new_column = column + move_column;
        if (is_in_bounderies(new_row, new_column)) {
            piece_t* p  = board[new_row][new_column];
            if (p && p->get_color() == by_white){
               if(p->get_type()==piece_type::king){
                    return true;
               }
           }
        }
    }
    // sliding attacks: orthogonal (rook/queen)
    static const int orthogonal[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    for (auto &dir : orthogonal) {
        int new_row = row + dir[0], new_column = column + dir[1];
        while (is_in_bounderies(new_row, new_column)) {
            piece_t* p = board[new_row][new_column];
            if (p) {
                if (p->get_color() == by_white) {
                    if(p->get_type()==piece_type::queen || p->get_type()==piece_type::rook)
                        return true;
                }
            break; // blocked by some piece
            }
            new_row += dir[0]; new_column += dir[1];
        }
    }
    static const int diagonal[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
    for (auto &dir : diagonal) {
        int new_row = row + dir[0], new_column = column + dir[1]; 
        while (is_in_bounderies(new_row, new_column)) {
            piece_t* p = board[new_row][new_column];
            if (p) {
            if (p->get_color() == by_white && (p->get_type()==piece_type::bishop || p->get_type()==piece_type::queen)) {
                return true;
            }
            break; // blocked by some piece
        }
            new_row += dir[0]; new_column += dir[1];
        }
    }
    return false;
}


coord board_t::position_king(bool is_white){
    if (is_white){
        return whiteKing[0].get_position();}
    else{
        return blackKing[0].get_position();}
}

std::vector<Move> board_t::castling_moves(bool is_white){
    std::vector<Move> res;
    int king_row = is_white? 7:0;
    int king_col = 4;
    piece_t* king_test = board[king_row][king_col];
    if(king_test == nullptr){
        return res;
    }
    if(king_test->get_type() != piece_type::king || king_test->get_color() != is_white){
        return res;
    }
    king_t* king = static_cast<king_t*>(king_test); //we know it is a king
    if(king->has_moved()){
        return res;
    }
    bool us = is_white;
    bool enemy = !is_white;
    if(is_square_attacked({king_row,king_col},enemy)){ //checking if king is in check, if it is it cannot castle
        return res;
    }
    //queen-side castle
    piece_t* rook_test = board[king_row][0];
    if(rook_test && rook_test->get_color() == us && rook_test->get_type() == piece_type::rook){
        rook_t* rook = static_cast<rook_t*>(rook_test); //we know it is a rook
        if(!rook->has_moved()){
            if(!board[king_row][3] && !board[king_row][2] && !board[king_row][1]){ //checking if squares are empty so we can castle
                if(!is_square_attacked({king_row,3},enemy) && !is_square_attacked({king_row,2},enemy)){ //seeing if the castling path is under attack
                    res.push_back(Move{{king_row,4},{king_row,2}});                } 
            }
        }
    }
    //king-side castle
    piece_t* rook_test2 = board[king_row][7];
    if(rook_test2 && rook_test2->get_color()==us && rook_test2->get_type() == piece_type::rook){
        rook_t* rook2 = static_cast<rook_t*>(rook_test2);
        if(!rook2->has_moved()){
            if(!board[king_row][5] && !board[king_row][6]){
                if(!is_square_attacked({king_row,5},enemy) && !is_square_attacked({king_row,6},enemy)){
                    res.push_back(Move{{king_row,4}, {king_row,6}});
                }
            }
        }
    }

    return res;
}

bool board_t::is_king_in_check(bool is_white){
    coord king_pos = position_king(is_white);
    bool check = is_square_attacked({king_pos.i, king_pos.j}, !is_white);
    return check;
}
    
std::vector<Move> board_t::all_possible_moves(bool is_white){
    std::vector<Move> out;
    
    for(int i = 0; i<8; i++ ){
        for(int j = 0; j<8;j++){
            piece_t* p = board[i][j];
            if(!p) continue; // if there is no piece, then no need to check for moves
            //if(!p->get_status()) continue; // if the piece is not alive, skip (TODO: is this necessary?)
            if(p->get_color() != is_white) continue; // if the piece is not of our color skip
            std::vector<Move> legal = p->get_legal_moves(this); // get all legal moves for this piece
            for(Move m : legal){
                UndoInfo u = make_move(m);
                if(!is_square_attacked(position_king(is_white), !is_white)){ // if after the move the king is not in check
                    out.push_back(m);
                }
                undo_move(u); // undo the move
            }
        }
    }
    return out;
}

void board_t::recompute_hash(){
    uint64_t h = 0;
    for(int i = 0; i<8; ++i){
        for(int j = 0; j <8; ++j){
            piece_t* p = board[i][j];
            if(!p) {continue;}
            if(!p->get_alive()) {continue;}
            int c = p->get_color() ? 0 : 1; //white is true and 0
            int pi = Zobrist::piece_index(p->get_type());
            int sq = Zobrist::square_index(i,j);
            if(pi>=0){
                h ^= Zobrist::piece[c][pi][sq];
            }
        }
    }
    //who is going to move XOR when black
    if(!white_to_move){
        h ^= Zobrist::who;
    }
    h^= Zobrist::castle[castle_rights & 0x0F];
    if(ep_file>= 0){
        h ^= Zobrist::ep_file[ep_file];
    }
    hash = h;
}
