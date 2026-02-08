#ifndef PLAYER_H
#define PLAYER_H
#include "board.h"
#include "search.h"
#include <unordered_map>
// create last move 
// white or black 

struct files_t {
    std::string history_file;
    std::string move_file;
};

struct player_t{
    board_t current_board;
    bool is_white; 
    Move last_move_played_by_opponent ;
    std::unordered_map<uint64_t, int> position_counts;

    void read_history_file_updating_board(std::string history_file);
    coord chess_to_coord(std::string chess); 
    std::string coord_to_chess(coord coord);
    files_t get_history_and_move_files(int argc, char* argv[]);
    void play(int argc, char* argv[]);
    void play_random(int argc, char* argv[]);
};

#endif

