#include <vector>
#include "board.h"
#include "piece.h"

coord::coord(int i, int j)
    : i{i}, j{j} {};

coord::coord() : i{0}, j{0} {};

piece_t::piece_t(coord position, bool color, piece_type type)
    : position{position}, color{color}, type(type), alive{true}{};

// piece_t accessors & mutators

coord piece_t::get_position() const {
    return position;
}

bool piece_t::get_color() const {
    return color;
}

piece_type piece_t::get_type() const {
    return type;
}

void piece_t::set_position(coord position){
    this->position = position;
}

bool piece_t::get_alive() const {
    return alive;
}

void piece_t::set_alive(bool alive_){
    alive = alive_;
}

// constructors for each piece type

pawn_t::pawn_t(coord position, bool color)
    : piece_t::piece_t(position, color,piece_type::pawn) {};

knight_t::knight_t(coord position, bool color)
    : piece_t::piece_t(position, color, piece_type::knight) {};

bishop_t::bishop_t(coord position, bool color)
    : piece_t::piece_t(position, color, piece_type::bishop) {};

rook_t::rook_t(coord position, bool color)
    : piece_t::piece_t(position, color, piece_type::rook), moved(false) {}; //initializing that it hasnt moved yet so we can castle

queen_t::queen_t(coord position, bool color)
    : piece_t::piece_t(position, color, piece_type::queen) {};

king_t::king_t(coord position, bool color)
    : piece_t::piece_t(position, color,piece_type::king), moved(false) {}; //initializing that it hasnt moved yet so we can castle

// get_legal_moves() for each piece type

std::vector<Move> pawn_t::get_legal_moves(board_t* board){
    // checking en passant possibility
    Move last_enemy_move = board->lastmove;
    bool is_en_passant = false;
    coord new_pos = last_enemy_move.to;
    if (last_enemy_move.from.i != -1){
        coord previous_pos = last_enemy_move.from;
        bool is_pawn_move = false;
        auto* p = board->board[new_pos.i][new_pos.j]; // checking if the last move was a pawn
        if (dynamic_cast<pawn_t*>(p) != nullptr) {
            is_pawn_move = true;
        }
        if (is_pawn_move){
            if (color == false){ // we are black and we check if white opponent moved piece from start to two ahead
                if (previous_pos.i == 6 && new_pos.i == 4){
                    is_en_passant = true;
                }
            } else { // we are white and we check if black opponent moved piece from start to two ahead
                if (previous_pos.i == 1 && new_pos.i == 3){
                    is_en_passant = true;
                }
            }
        }
    }

    // pawn move logic
    coord pos = get_position();
    std::vector<Move> res;
    if (color == false){ // black pawn
        if (pos.i+1 <= 7){
            //block in front
            if (board->board[pos.i+1][pos.j] == nullptr){
                if (pos.i == 6){ // case: promotion (we are black and reach the last row)
                    Move m;
                    m.from = pos;
                    m.to = {pos.i+1, pos.j};
                    m.promoted_to = piece_type::queen;
                    res.push_back(m);
                    m.promoted_to = piece_type::knight;
                    res.push_back(m);
                }
                else{
                    Move m;
                    m.from = pos;
                    m.to = {pos.i+1, pos.j};
                    res.push_back(m);
                }
            } 
            // diagonals
            if (pos.j-1 >= 0){ // diag right
                auto* p = board->board[pos.i+1][pos.j-1];
                if ((p != nullptr && p->get_color() == true) || (is_en_passant && new_pos.i == pos.i && new_pos.j == pos.j-1)) { // checking if diag is black or if en passant
                    if (pos.i == 6){ // case: promotion (we are black and reach the last row)
                        Move m;
                        m.from = pos;
                        m.to = {pos.i+1, pos.j-1};
                        m.promoted_to = piece_type::queen;
                        res.push_back(m);
                        m.promoted_to = piece_type::knight;
                        res.push_back(m);
                    }
                    else{
                        Move m;
                        m.from = pos;
                        m.to = {pos.i+1, pos.j-1};
                        res.push_back(m);
                    }
                }
            }
            if (pos.j+1 <= 7){ // diag left
                auto* p = board->board[pos.i+1][pos.j+1];
                if ((p != nullptr && p->get_color() == true) || (is_en_passant && new_pos.i == pos.i && new_pos.j == pos.j+1)) { // checking if diag is black or if en passant
                    if (pos.i == 6){ // case: promotion (we are black and reach the last row)
                        Move m;
                        m.from = pos;
                        m.to = {pos.i+1, pos.j+1};
                        m.promoted_to = piece_type::queen;
                        res.push_back(m);
                        m.promoted_to = piece_type::knight;
                        res.push_back(m);
                    }
                    else{
                        Move m;
                        m.from = pos;
                        m.to = {pos.i+1, pos.j+1};
                        res.push_back(m);
                    }
                }   
            }
        }
        if (pos.i == 1){ // starting position block two in front
            if (board->board[pos.i+1][pos.j] == nullptr && board->board[pos.i+2][pos.j] == nullptr){
                Move m;
                m.from = pos;
                m.to = {pos.i+2, pos.j};
                res.push_back(m);
            } 
        }
    } else if (color == true){ // white pawn
        if (pos.i-1 >= 0){
            // block in front
            if (board->board[pos.i-1][pos.j] == nullptr){
                if (pos.i == 1){ // case: promotion (we are white and reach the last row)
                    Move m;
                    m.from = pos;
                    m.to = {pos.i-1, pos.j};
                    m.promoted_to = piece_type::queen;
                    res.push_back(m);
                    m.promoted_to = piece_type::knight;
                    res.push_back(m);
                }
                else{
                    Move m;
                    m.from = pos;
                    m.to = {pos.i-1, pos.j};
                    res.push_back(m);
                }
            } 
            // diagonals
            if (pos.j-1 >= 0){ // diag left
                auto* p = board->board[pos.i-1][pos.j-1];
                if ((p != nullptr && p->get_color() == false) || (is_en_passant && new_pos.i == pos.i && new_pos.j == pos.j-1)) {
                    if (pos.i == 1){ // case: promotion (we are white and reach the last row)
                        Move m;
                        m.from = pos;
                        m.to = {pos.i-1, pos.j-1};
                        m.promoted_to = piece_type::queen;
                        res.push_back(m);
                        m.promoted_to = piece_type::knight;
                        res.push_back(m);
                    }
                    else{
                        Move m;
                        m.from = pos;
                        m.to = {pos.i-1, pos.j-1};
                        res.push_back(m);
                    }
                }
            }
            if (pos.j+1 <= 7){ // diag right
                auto* p = board->board[pos.i-1][pos.j+1];
                if ((p != nullptr && p->get_color() == false) || (is_en_passant && new_pos.i == pos.i && new_pos.j == pos.j+1)) {
                    if (pos.i == 1){ // case: promotion (we are white and reach the last row)
                        Move m;
                        m.from = pos;
                        m.to = {pos.i-1, pos.j+1};
                        m.promoted_to = piece_type::queen;
                        res.push_back(m);
                        m.promoted_to = piece_type::knight;
                        res.push_back(m);
                    }
                    else{
                        Move m;
                        m.from = pos;
                        m.to = {pos.i-1, pos.j+1};
                        res.push_back(m);
                    }
                }
            }
        }
        if (pos.i == 6){ // starting position block two in front
            if (board->board[pos.i-1][pos.j] == nullptr && board->board[pos.i-2][pos.j] == nullptr){
                Move m;
                m.from = pos;
                m.to = {pos.i-2, pos.j};
                res.push_back(m);
            } 
        }
    }
    return res;
}

std::vector<Move> knight_t::get_legal_moves(board_t* board){
    coord pos = get_position();
    std::vector<Move> out;
    // TODO: OPTIMISE THIS CHECK - IF i-1 IS ALREADY OUT OF BOUNDS, THEN OBV I-2 WILL BE OUT OF BOUNDS
    if (pos.i-2 >= 0 && pos.j+1 <= 7){
        if (board->board[pos.i-2][pos.j+1] == nullptr || board->board[pos.i-2][pos.j+1]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i-2, pos.j+1};
            out.push_back(m);
        }
    }
    if (pos.i-1 >= 0 && pos.j+2 <= 7){
        if (board->board[pos.i-1][pos.j+2] == nullptr || board->board[pos.i-1][pos.j+2]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i-1, pos.j+2};
            out.push_back(m);
        }
    }
    if (pos.i+2 <= 7 && pos.j+1 <= 7){
        if (board->board[pos.i+2][pos.j+1] == nullptr || board->board[pos.i+2][pos.j+1]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i+2, pos.j+1};
            out.push_back(m);
        }    
    }
    if (pos.i+1 <= 7 && pos.j+2 <= 7){
        if (board->board[pos.i+1][pos.j+2] == nullptr || board->board[pos.i+1][pos.j+2]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i+1, pos.j+2};
            out.push_back(m);
        }    
    }

    if (pos.i-2 >= 0 && pos.j-1 >= 0){
        if (board->board[pos.i-2][pos.j-1] == nullptr || board->board[pos.i-2][pos.j-1]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i-2, pos.j-1};
            out.push_back(m);
        }
    }
    if (pos.i-1 >= 0 && pos.j-2 >= 0){
        if (board->board[pos.i-1][pos.j-2] == nullptr || board->board[pos.i-1][pos.j-2]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i-1, pos.j-2};
            out.push_back(m);             
        }    
    }
    if (pos.i+2 <= 7 && pos.j-1 >= 0){
        if (board->board[pos.i+2][pos.j-1] == nullptr || board->board[pos.i+2][pos.j-1]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i+2, pos.j-1};
            out.push_back(m);
        }    
    }
    if (pos.i+1 <= 7 && pos.j-2 >= 0){
        if (board->board[pos.i+1][pos.j-2] == nullptr || board->board[pos.i+1][pos.j-2]->color != color){
            Move m;
            m.from = pos;
            m.to = {pos.i+1, pos.j-2};
            out.push_back(m);
        }    
    }

    return out;
}

std::vector<Move> bishop_t::get_legal_moves(board_t* board){
    // TODO: OPTIMISE THIS - MAKE A HELPER FUNCTION FOR DIAGONAL MOVES SINCE QUEEN USES SAME LOGIC
    // also, arent the comments the wrong way around? up-right should be i-1 j+1?
    std::vector<Move> res;
    coord pos = get_position();
    //up-right
    int i = pos.i +1;
    int j = pos.j + 1;
    while (i<8 && j<8){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m;
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m;
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i++;
        j++;
    }
    //up-left
    i = pos.i +1;
    j = pos.j - 1;
    while(i<8 && j >= 0){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m;
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m;
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i++;
        j--;
    }
    
    //down-right
    i = pos.i -1;
    j = pos.j + 1;
    while(i>= 0 && j <8){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m;
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m;
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i--;
        j++;
    }
    //down-left
    i = pos.i -1;
    j = pos.j -1;
    while(i>= 0 && j >=0){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m;
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m;
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i--;
        j--;
    }
    return res;
}

std::vector<Move> rook_t::get_legal_moves(board_t* board){
    std::vector<Move> res;
    coord coord = get_position();
    //right
    for(int i = coord.i+1; i < 8;i++){ // FIX: this was starting from its own square which would break straight away (coord.i instead of coord.i+1) similar for all other + queen rook type
        if(board->board[i][coord.j] != nullptr){
            if(board->board[i][coord.j]->get_color() != color){
                Move m;
                m.from = coord;
                m.to = {i,coord.j};
                res.push_back(m);
            }
            break;
        }
        else{
            Move m;
            m.from = coord;
            m.to = {i,coord.j};
            res.push_back(m);
        }
    }
    //left
    for(int i = coord.i-1; i >= 0;i--){ 
        if(board->board[i][coord.j] != nullptr){
            if(board->board[i][coord.j]->get_color() != color){
                Move m;
                m.from = coord;
                m.to = {i,coord.j};
                res.push_back(m);
            }
            break;
        }
        else{
            Move m;
            m.from = coord;
            m.to = {i,coord.j};
            res.push_back(m);
        }
    }
    //up
    for(int j = coord.j+1; j < 8;j++){
        if(board->board[coord.i][j] != nullptr){
            if(board->board[coord.i][j]->get_color() != color){
                Move m;
                m.from = coord;
                m.to = {coord.i,j};
                res.push_back(m);
            }
            break;
        }
        else{
            Move m;
            m.from = coord;
            m.to = {coord.i,j};
            res.push_back(m);
        }
    }
    //down 
    for(int j = coord.j-1; j >=0;j--){
        if(board->board[coord.i][j] != nullptr){
            if(board->board[coord.i][j]->get_color() != color){
                Move m;
                m.from = coord;
                m.to = {coord.i,j};
                res.push_back(m);
            }
            break;
        }
        else{
            Move m;
            m.from = coord;
            m.to = {coord.i,j};
            res.push_back(m);
        }
    }
    return res;
}

std::vector<Move> queen_t::get_legal_moves(board_t* board){
    //bishop type moves
    std::vector<Move> res;
    coord pos = get_position();
    //up-right
    int i = pos.i +1;
    int j = pos.j + 1;
    while (i<8 && j<8){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m; 
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m; 
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i++;
        j++;
    }
    //up-left
    i = pos.i +1;
    j = pos.j - 1;
    while(i<8 && j >= 0){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m; 
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m; 
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i++;
        j--;
    }
    
    //down-right
    i = pos.i -1;
    j = pos.j + 1;
    while(i>= 0 && j <8){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m; 
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m; 
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);        
        }
        i--;
        j++;
    }
    //down-left
    i = pos.i -1;
    j = pos.j -1;
    while(i>= 0 && j >=0){
        if (board->board[i][j] != nullptr){
            if (board->board[i][j]->get_color() != color){
                Move m; 
                m.from = pos;
                m.to = {i,j};
                res.push_back(m);
            } 
            break;
        } else {
            Move m; 
            m.from = pos;
            m.to = {i,j};
            res.push_back(m);
        }
        i--;
        j--;
    }
    //rook-type checking
    //right
    for(int i = pos.i+1; i < 8;i++){
        if(board->board[i][pos.j] != nullptr){
            if(board->board[i][pos.j]->get_color() != color){
                Move m; 
                m.from = pos;
                m.to = {i,pos.j};
                res.push_back(m);
            }
            break;
        }
        else{
            Move m;
            m.from = pos;
            m.to = {i,pos.j};
            res.push_back(m);
        }
    }
    //left
    for(int i = pos.i-1; i >= 0;i--){
        if(board->board[i][pos.j] != nullptr){
            if(board->board[i][pos.j]->get_color() != color){
                Move m; 
                m.from = pos;
                m.to = {i,pos.j};
                res.push_back(m);
            }
            break;
        }
        else{
            Move m; 
            m.from = pos;
            m.to = {i,pos.j};
            res.push_back(m);
        }
    }
    //up
    for(int j = pos.j+1; j < 8;j++){
        if(board->board[pos.i][j] != nullptr){
            if(board->board[pos.i][j]->get_color() != color){
                Move m;
                m.from = pos;
                m.to = {pos.i,j};
                res.push_back(m);
                }
            break;
        }
        else{
            Move m;
            m.from = pos;
            m.to = {pos.i,j};
            res.push_back(m);        
        }
    }
    //down 
    for(int j = pos.j-1; j >= 8;j--){
        if(board->board[pos.i][j] != nullptr){
            if(board->board[pos.i][j]->get_color() != color){
                Move m;
                m.from = pos;
                m.to = {pos.i,j};
                res.push_back(m);            
            }
            break;
        }
        else{
            Move m;
            m.from = pos;
            m.to = {pos.i,j};
            res.push_back(m);        
        }
    }
    
    return res;
}

std::vector<Move> king_t::get_legal_moves(board_t* board){
    std::vector<Move> res;
    coord pos = get_position();

    // we see all the possible variations of moves and test for the boundaries

    for(int di =-1;di <= 1;di++){
        for(int dj = -1; dj<= 1;dj++){
            if(di == 0 && dj == 0) continue;
            int ni = pos.i + di;
            int nj = pos.j + dj;
            if(nj >= 0 && nj <8 && ni >= 0 && ni<8){
                if(!board->is_square_attacked({ni,nj}, !color)){ // fix (color -> !color)
                    if (board->board[ni][nj] == nullptr || board->board[ni][nj]->get_color() != color){ // need to check if there is not our own piece there 
                        Move m;
                        m.from = pos;
                        m.to = {ni,nj};
                        res.push_back(m);
                    }
                }
            }        
        }
    }
    return res;
}