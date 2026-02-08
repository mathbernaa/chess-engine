#include "search.h"
#include <algorithm> //for sort
#include <unordered_map>

std::chrono::steady_clock::time_point g_deadline;
std::atomic<bool> g_stop{false};
std::atomic<bool> g_timeout_reported{false};

static thread_local uint32_t g_nodes = 0;

inline bool should_stop() { // check time every 1024 nodes 
    if ((++g_nodes & 1023u) == 0u) {
        if (time_up()) {
            g_stop.store(true, std::memory_order_relaxed);
            return true;
        }
    }
    return g_stop.load(std::memory_order_relaxed);
}

const int MAX_PLY_DEPTH = 32; // we can change this if we achieve better depth but this is just a safeguard
static Move killer_moves[MAX_PLY_DEPTH][2]; // static means these persist across recursive function calls
static bool killer_valid[MAX_PLY_DEPTH][2];


// DEBUGGING FUNCTION: returns the name of the piece type
static const char* piece_type_name(piece_type t) {
    switch (t) {
        case piece_type::pawn:   return "pawn";
        case piece_type::knight: return "knight";
        case piece_type::bishop: return "bishop";
        case piece_type::rook:   return "rook";
        case piece_type::queen:  return "queen";
        case piece_type::king:   return "king";
        default: return "none";
    }
}
// aux function for ordering moves
int piece_type_to_piece_value(piece_type t) {
    switch (t) {
        case piece_type::pawn:   return values::PAWN;
        case piece_type::knight: return values::KNIGHT;
        case piece_type::bishop: return values::BISHOP;
        case piece_type::rook:   return values::ROOK;
        case piece_type::queen:  return values::QUEEN;
        case piece_type::king:   return values::KING;
        default: return 0;
    }
}

static bool would_cause_threefold(board_t* board, std::unordered_map<uint64_t, int>& position_counts, Move& m){
    UndoInfo u = board->make_move(m);
    uint64_t new_hash = board->hash;
    board->undo_move(u);
    if(position_counts.find(new_hash) != position_counts.end() && position_counts[new_hash] >=1){
        return true;
    }
    else{
        return false;
    }
}

// this function orders our moves to facilitate alpha-beta pruning - we evaluate high moves to eliminate branches faster
std::vector<Move> order_moves(board_t* board, std::vector<Move> moves, int ply, const Move* tt_best = nullptr) {
    std::vector<std::pair<Move, int>> move_scores;
    for (Move m: moves) {
        piece_t* mover = board->get_piece_at(m.from);
        piece_t* target = board->get_piece_at(m.to);
        // we value en passant as it creates a lot of changes (which are most likely good for us) in the board state same goes for promotion
        bool en_passant = (mover->get_type() == piece_type::pawn && m.to.j != m.from.j && target == nullptr);
        bool promotion = (m.promoted_to != piece_type::none);
        bool capture = (target != nullptr) || en_passant;


        int mover_val = piece_type_to_piece_value(mover->get_type());
        // if en passant then value of pawn if capture then val of captured piece else 0 
        int target_val = en_passant ? values::PAWN : (target ? piece_type_to_piece_value(target->get_type()) : 0);
        int cap_score = target_val*10 - mover_val; // prioritize capturing high value pieces with low value pieces
        int score = 0;
        if (capture) {
            score += 20000 + cap_score; // captures are very good
        } else if (promotion) {
            score += 10000; // promotions are also very good
        } else { // KILLER MOVES are killer because they have caused beta cutoffs in the past
            if (!capture && !promotion) {
                if (ply >= 0 && ply < MAX_PLY_DEPTH && killer_valid[ply][0] && moves_equal(m, killer_moves[ply][0])) {
                    score += 9000;
                }
                else if (ply >= 0 && ply < MAX_PLY_DEPTH && killer_valid[ply][1] && moves_equal(m, killer_moves[ply][1])) {
                    score += 8000;
                }   
            }
        }
        if (tt_best && moves_equal(m, *tt_best)) {
            score += 50000; // force TT move to the front after sorting
        }
        move_scores.push_back({m, score});
    }

    // sort moves based on score in descending order (from stackoverflow)
    std::sort(move_scores.begin(), move_scores.end(), [](const auto& a, const auto& b) {return a.second > b.second;});
    std::vector<Move> ordered_moves;
    for (auto& p : move_scores) {
        ordered_moves.push_back(p.first);
    }
    return ordered_moves;
};

int evaluate_wrt_side(board_t* board, bool is_white) {
    // Reminder: our current evaluation function assumes white is maximizing player so this 
    // just corrects for negamax. Example: if black is playing, we want to return negative of 
    // our current evaluation. 
    int score = evaluate(board);
    return is_white ? score : -score;
}

// at depth 0: we call this function in case the next best move is amazing and we missed it
int quiescence(board_t* board, int alpha, int beta, bool is_white, int ply) {
    if (should_stop()) return alpha;
    bool in_check = board->is_king_in_check(is_white);
    int base_score = evaluate_wrt_side(board, is_white);
    if (!in_check) {
        if (base_score >= beta) {
            return beta;
        }
        if (base_score > alpha) {
            alpha = base_score;
        }
    }
    std::vector<Move> moves = board->all_possible_moves(is_white);
    std::vector<Move> castles = board->castling_moves(is_white);
    moves.insert(moves.end(),castles.begin(),castles.end());

    std::vector<Move> relevant; // only captures and promotions 
    if (moves.empty()) { // we are in checkmate or stalemate
        return in_check ? -10000 - 10*ply : alpha;
    }
    if (in_check) {
        relevant = moves; // must consider all evasions
    } else {
        for (Move m : moves) {
            if (should_stop()) return alpha; 
            piece_t* target = board->get_piece_at(m.to);
            bool en_passant = (board->get_piece_at(m.from)->get_type() == piece_type::pawn && m.to.j != m.from.j && target == nullptr);
            bool promotion = (m.promoted_to != piece_type::none);
            bool capture = (target != nullptr) || en_passant;
            if (capture || promotion) {
                relevant.push_back(m);
            }
        }
    }
    std::vector<Move> ordered_moves = order_moves(board, relevant, ply, nullptr);
    for (Move m : ordered_moves) {
        if (should_stop()) return alpha; 
        UndoInfo u = board->make_move(m);
        int score = -quiescence(board, -beta, -alpha, !is_white, ply + 1);
        board->undo_move(u);
        if (score >= beta) {
            return beta;
        }
        if (score > alpha) {
            alpha = score;
        }
    }
    return alpha;
}


// negamax func - TODO: implement alpha-beta pruning
// Note: side_playing is 1 for white, -1 for black (simplifies evaluation)
// negamax returns the score of the best move found, NOT the move itself
int negamax(board_t* board, int depth, int alpha, int beta, bool is_white, int ply) {
    if (should_stop()) return alpha;
    const int original_alpha = alpha;
    const int original_beta = beta;
    TTentry &entry = TT[tt_index(board->hash)]; //probing the transposition table using the current hash
    if(entry.key == board->hash && entry.depth >= depth){ //if our entry is the current position and has been search at a greater or eqaul depth we reuse it
        if(entry.flag == TT_exact){return entry.score;} //if we have the exact score we can return it
        if(entry.flag== TT_lower) {alpha = std::max(alpha,entry.score);} //setting the lower bound
        else if(entry.flag == TT_upper) {beta = std::min(beta, entry.score);} //setting the upper bound
        if(alpha >= beta) {return entry.score;} //if our bounds collapse we can prune this node
        
    }

    if (depth == 0) { // or game over? idk if we implemented this yet
        return quiescence(board, alpha, beta, is_white, ply); // No move, just return evaluation
    }
    int best = -10000; // very low value
    Move best_move;
    std::vector<Move> moves = board->all_possible_moves( is_white); // moves possible for the player
    std::vector<Move> castles = board->castling_moves(is_white);
    moves.insert(moves.end(),castles.begin(),castles.end());

    if (moves.empty()) {
        // no legal moves: we are in checkmate or stalemate
        if (board->is_king_in_check(is_white)) {
            return -10000 - 10*depth; // we prefer to be checkmated later rather than sooner
        } else {
            return 0; // stalemate is neutral
        }
    }

    //move ordering with the transposition table
    if(entry.key == board->hash && entry.depth >= 0){ //if we have seen this position before, we store the best move first, as it is more probable that it will be the best in other cases
        for(size_t k = 0; k < moves.size(); k++){
            if(moves_equal(moves[k],entry.best)){
                std::swap(moves[0],moves[k]);
                break;
            }
        }
    }
    // if a best move is stored in the TT entry, we use it to order moves
    const Move* tt_best = (entry.key == board->hash) ? &entry.best : nullptr;
    std::vector<Move> ordered_moves = order_moves(board, moves, ply, tt_best);
    for (Move m : ordered_moves) {
        if (should_stop()) return alpha; 
        UndoInfo u = board->make_move(m);
        int score = -negamax(board, depth - 1, -beta, -alpha, !is_white, ply + 1);
        board->undo_move(u);
         if (should_stop()) return alpha; 
        if (score > best) {
            best = score;
            best_move = m;
        }
        if(score > alpha){
            alpha = score;
        }
        if(alpha >= beta){ 
            // explanation: a killer move is a move that is so good that the opponent will never allow it, so we can prune the rest of the moves
            // hence we want to keep this move for future reference - we put it at the top of our move ordering (it will probably prune again! which is more efficient)
            piece_t* target = board->get_piece_at(m.to);
            bool en_passant = (board->get_piece_at(m.from)->get_type() == piece_type::pawn && m.to.j != m.from.j && target == nullptr);
            bool capture = (target != nullptr) || en_passant;
            bool promotion = (m.promoted_to != piece_type::none);

            if (!capture && !promotion &&ply < MAX_PLY_DEPTH) {
                // if it's not a capture, we consider it for killer move
                // if we dont have a killer move stored at [0] or the move is different from the one stored there, we update
                if (!killer_valid[ply][0] || !moves_equal(m, killer_moves[ply][0])) {
                    killer_moves[ply][1] = killer_moves[ply][0];
                    killer_valid[ply][1] = killer_valid[ply][0];
                    killer_moves[ply][0] = m;
                    killer_valid[ply][0] = true;
                } else if (!killer_valid[ply][1] || !moves_equal(m, killer_moves[ply][1])) {
                    killer_moves[ply][1] = m;
                    killer_valid[ply][1] = true;
                }
            }
            break;
        }
    }

    //storing our result in transposition table
    if (!g_stop.load(std::memory_order_relaxed)) {
        if(entry.key != board->hash || entry.depth <= depth){ //if it is a new position or our depth is greater we rewrite the table
            entry.key = board->hash;
            entry.depth = depth;
            entry.score = best;
            entry.best = best_move;
            //checking which bound are we storing
            if(best<=original_alpha){entry.flag = TT_upper;}
            else if(best >= original_beta) {entry.flag = TT_lower;}
            else {entry.flag = TT_exact;}
        }
    }

    return best;
}


Move search_best_move(board_t* board, int depth, bool is_white, std::unordered_map<uint64_t, int>& position_counts) {
    using clock = std::chrono::steady_clock;   
    g_stop.store(false, std::memory_order_relaxed);
    g_timeout_reported.store(false, std::memory_order_relaxed);
    g_nodes = 0;
    g_deadline = clock::now() + std::chrono::milliseconds(9500);
    int best_score = -100000; // very low value
    std::vector<Move> moves = board->all_possible_moves( is_white); // moves possible for the player
    std::vector<Move> castles = board->castling_moves(is_white);
    moves.insert(moves.end(),castles.begin(),castles.end());
    bool found = false;
    Move best_move = moves[0];  // first legal move just in case 
    for (int d = 0; d < MAX_PLY_DEPTH; ++d) {
        killer_valid[d][0] = killer_valid[d][1] = false;
    }

    for (Move m : moves) {
        // std::cout << "Considering move: " << m.from.i << "," << m.from.j << " to " << m.to.i << "," << m.to.j << "\n";
        // std::cout << "the piece at from is of type " << piece_type_name(board->get_piece_at(m.from)->get_type()) << "\n";
        if (time_up()) { g_stop.store(true, std::memory_order_relaxed); break; }
        if(would_cause_threefold(board, position_counts, m)){
            continue; 
        }
        UndoInfo u = board->make_move(m);
        int score = -negamax(board, depth - 1, -100000, 100000, !is_white, 1);
        board->undo_move(u);
        if (g_stop.load(std::memory_order_relaxed)) break;
        if (score > best_score) {
            best_score = score;
            best_move = m;
            found = true;
        }
    }
    if(!found){ //all moves cause threefold repetition
        for(Move m : moves){
            if (time_up()) break;
            UndoInfo u = board->make_move(m);
            int score = -negamax(board, depth - 1, -100000, 100000, !is_white,1);
            board->undo_move(u);
            if (score > best_score) { best_score = score; best_move = m; }
        }
    }
    return best_move;
}

Move random_move(board_t* board, bool is_white){
    std::vector<Move> moves = board->all_possible_moves( is_white); 
    std::vector<Move> castles = board->castling_moves(is_white);
    moves.insert(moves.end(),castles.begin(),castles.end());
    int n = moves.size();
    if (n == 0) {
        std::cout << "No possible moves! ChessGPT probably won the game.\n";
    }
    int randn = rand() % n;
    return moves.at(randn);
}