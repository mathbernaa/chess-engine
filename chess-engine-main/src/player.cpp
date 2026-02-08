#include <iostream>
#include <string>
#include <fstream>
#include "player.h"
#include "search.h"
#include "opening_moves.h"

std::string player_t::coord_to_chess(coord coord){
    char x = 'a' + coord.j; // columns
    char y = '8' - coord.i; // rows
    // std::string(1, x) creates a string of length 1 with the character x
    // this is necessary because we cannot directly concatenate char and char
    return std::string(1, x) + std::string(1, y);
}

coord player_t::chess_to_coord(std::string chess){
    int j = chess[0] - 'a';
    int i = '8' - chess[1]; 
    return coord(i, j);
}

files_t player_t::get_history_and_move_files(int argc, char* argv[]){ // get the history and move files from command line arguments
    std::string history_file; //name the history file 
    std::string move_file; // name the move file
    for (int i = 1; i < argc; i++) {    
        if (std::string(argv[i])=="-H" && i + 1 < argc) {
            history_file = argv[++i];
        } else if (std::string(argv[i])== "-m" && i + 1 < argc) {
            move_file = argv[++i];
        }
    }
    return files_t{history_file, move_file};
}

void player_t::read_history_file_updating_board(std::string history_file){ // I simplified the function using make_move it was too long for nothing 
    std::ifstream in(history_file);//open history file 
    std::string line;// name the line 
    coord old_place;
    coord new_place;
    int number_of_lines = 0;
    this->is_white = true; // at beginning we are white
    position_counts.clear();
    position_counts[current_board.hash] = 1; // initial position

    while (std::getline(in, line)) {
        old_place = chess_to_coord(line.substr(0, 2));//fist two characters of the line 
        new_place = chess_to_coord(line.substr(2, 2));// last two characters in line
        Move m(old_place, new_place);
        // Case of Promotion: 
        if (line.size() != 4) {
            const char piece = line.back();
            if      (piece == 'q') m.promoted_to = piece_type::queen;
            else if (piece == 'r') m.promoted_to = piece_type::rook;
            else if (piece == 'b') m.promoted_to = piece_type::bishop;
            else if (piece == 'k') m.promoted_to = piece_type::knight;  
        }
        current_board.make_move(m);
        position_counts[current_board.hash]++; //for each position count how many times we have seen it0
        number_of_lines++;
    }
    if (number_of_lines > 0) {
        this->last_move_played_by_opponent = current_board.lastmove;
    }
    // know if we are white of black
    this->is_white = (number_of_lines % 2 == 0);
    // ---- DEBUG TEST: hash consistency ----
    uint64_t inc = current_board.hash;
    current_board.recompute_hash();
    uint64_t rec = current_board.hash;

    if (inc != rec) {
        std::cerr << "HASH MISMATCH after replay!\n";
        std::cerr << "incremental: " << inc << "\n";
        std::cerr << "recomputed : " << rec << "\n";
    } else {
        //std::cout << "Hash OK after replay.\n";
    }
}

static int choose_search_depth(board_t* board, bool is_white){
    int total_pieces = 0;
    for(int i = 0; i<8; i++){
        for(int j =0; j <8; j++){
            piece_t* p = board->board[i][j];
            if(p && p->get_alive()){
                total_pieces++;
            }
        }
    }
    int total_moves = board->all_possible_moves(is_white).size();
    int depth = 3; // WE CAN CHANGE THIS 
    if(total_pieces <= 10){
        depth = 5;
    }
    else if(total_pieces <= 24){
        depth = 4;
    }
    if(total_moves <= 10){
        depth += 1;
    }
    if (total_moves <= 5) {
        depth += 1;
    }
    if (depth >6){depth = 6;}
    return depth;
    
}

void player_t::play(int argc, char* argv[]){
    //If we do NOT call srand(), then rand() always produces the exact same sequence of numbers every time you run your program.
    srand(time(0)); // seed the random number generator with the current time
    files_t files = get_history_and_move_files(argc, argv);
    read_history_file_updating_board(files.history_file); // creates the board from history file
    //std::cout << "our color is " << (is_white ? "white" : "black") << "\n";
    
    // ------------------- CODE FOR RANDOM MOVE ------------------
    // std::vector<Move> moves = current_board.all_possible_moves( is_white); // moves possible for the player
    // std::vector<Move> castles = current_board.castling_moves(is_white);
    // moves.insert(moves.end(),castles.begin(),castles.end());
    // std::cout << "number of possible moves: " << moves.size() << "\n";
    
    // for (const Move& m : moves) {
    //     std::cout << coord_to_chess(m.from) << coord_to_chess(m.to) << "\n";
    // }
    // Move move_played = random_move(moves); // select a random move from the possible
    // --------------------------------------------------------------
    Move best_opening_move;
    bool found=get_opening_book_move( current_board,best_opening_move);
    if(best_opening_move.from.i== best_opening_move.to.i && best_opening_move.from.j == best_opening_move.to.j){
            found=false;
        }
    if (found){
        //std::cout << "Book move found!\n";
        std::ofstream out(files.move_file); // open the move file to write the move played
        out << coord_to_chess(best_opening_move.from); // write the from coordinate
        out << coord_to_chess(best_opening_move.to);// write the to coordinate
        out.close();
        //std::cout << "move played: " << coord_to_chess(best_opening_move.from) << coord_to_chess(best_opening_move.to) << "\n";
        //std::cout << "in coordinates: from (" << best_opening_move.from.i << "," << best_opening_move.from.j << ") to (" << best_opening_move.to.i << "," << best_opening_move.to.j << ")\n";
        return;
    }
    int depth = choose_search_depth(&current_board, is_white);
    Move move_played = search_best_move(&current_board, depth, is_white,position_counts); // search for the best move using negamax with depth 3
    piece_t* moved_piece = current_board.get_piece_at(move_played.from);
    if(moved_piece->get_type() == piece_type::rook){
        static_cast<rook_t*>(moved_piece)->set_moved(true);
    }
    if(moved_piece->get_type() == piece_type::king){
        static_cast<king_t*>(moved_piece)->set_moved(true);
    }
    std::string p = ""; // by default there is no promotion 
    if (move_played.promoted_to != piece_type::none){
        if (move_played.promoted_to == piece_type::queen){
            p = "q";
        }
        else if (move_played.promoted_to == piece_type::knight){
            p = "k";
        }
    }

    std::ofstream out(files.move_file); // open the move file to write the move played
    out << coord_to_chess(move_played.from); // write the from coordinate
    out << coord_to_chess(move_played.to) << p;// write the to coordinate
    out.close();
    std::cout << "move played: " << coord_to_chess(move_played.from) << coord_to_chess(move_played.to) << p << "\n";
    std::cout << "in coordinates: from (" << move_played.from.i << "," << move_played.from.j << ") to (" << move_played.to.i << "," << move_played.to.j << ")\n";
}

void player_t::play_random(int argc, char* argv[]){
    srand(time(0)); // seed the random number generator with the current time
    files_t files = get_history_and_move_files(argc, argv);
    read_history_file_updating_board(files.history_file); // creates the board from history file

    Move move_played = random_move(&current_board, is_white); // search for the best move using negamax with depth 3

    piece_t* moved_piece = current_board.get_piece_at(move_played.from);
    if(moved_piece->get_type() == piece_type::rook){
        static_cast<rook_t*>(moved_piece)->set_moved(true);
    }
    if(moved_piece->get_type() == piece_type::king){
        static_cast<king_t*>(moved_piece)->set_moved(true);
    }
    std::string p = ""; // by default there is no promotion 
    if (move_played.promoted_to != piece_type::none){
        if (move_played.promoted_to == piece_type::queen){
            p = "q";
        }
        else if (move_played.promoted_to == piece_type::knight){
            p = "k";
        }
    }

    std::ofstream out(files.move_file); // open the move file to write the move played
    out << coord_to_chess(move_played.from); // write the from coordinate
    out << coord_to_chess(move_played.to) << p;// write the to coordinate
    out.close();
    std::cout << "move played: " << coord_to_chess(move_played.from) << coord_to_chess(move_played.to) << p << "\n";
    std::cout << "in coordinates: from (" << move_played.from.i << "," << move_played.from.j << ") to (" << move_played.to.i << "," << move_played.to.j << ")\n";
}