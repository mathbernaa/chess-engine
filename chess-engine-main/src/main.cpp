#include <iostream>
#include <string>
#include <fstream>
#include "player.h"
# include "opening_moves.h"
# include "opening_book.h"
#include <iomanip>

std::string coord_to_string(coord coord){
    char x = 'a' + coord.j; // columns
    char y = '8' - coord.i; // rows
    return std::string(1, x) + std::string(1, y);
}

// sim func to append the move played to history file so we can sim adversial
void append_move_to_history(const std::string& hist,const std::string& move){
    std::cout << "Appending move to history file \n" << std::endl;
    std::ifstream move_in(move);
    std::string line;
    std::getline(move_in, line);  // read one line from move.txt
    std::ofstream history_out(hist, std::ios::app);
    history_out << line << '\n';  // append to history.txt
    history_out.close();
    // Clear the move file so the same move isn't appended repeatedly
    std::ofstream move_out(move, std::ios::trunc);
    move_out.close();
}


int main(int argc, char* argv[]) {
    //std::cout << "Chess engine starting..." << std::endl;

    // for (int i = 0; i < 40; i++) {
    //     player_t player; 
    //     player_t random_player;
    //     player.play(argc, argv); // stil working on it 
    //     append_move_to_history("../history.txt", "../move.txt");
    //     random_player.play_random(argc, argv);
    //     append_move_to_history("../history.txt", "../move.txt");
    // }


    
    player_t player; 
    player.play(argc, argv); // stil working on it 


    
    return 1; 
}
