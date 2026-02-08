#ifndef SEARCH_H
#define SEARCH_H
#include "eval.h"
#include <cmath>
#include <unordered_map>
#include <chrono>
#include <atomic>
#include <iostream>
extern std::chrono::steady_clock::time_point g_deadline;
extern std::atomic<bool> g_stop;
extern std::atomic<bool> g_timeout_reported;

inline bool time_up() {
    if (g_stop.load(std::memory_order_relaxed))
        return true;

    if (std::chrono::steady_clock::now() >= g_deadline) {
        if (!g_timeout_reported.exchange(true, std::memory_order_relaxed)) {
            std::cerr << "[SEARCH] TIMEOUT reached\n";
        }
        return true;
    }
    return false;
}
// TODO : alpha beta, zobrist hashing, magic numbers (to be researched further)

enum TTflag : uint8_t {
    TT_exact = 1, TT_lower =0, TT_upper =2
};

struct TTentry {
    uint64_t key = 0;
    int depth = -1;
    int score = 0 ;
    uint8_t flag = TT_exact;
    Move best;
};
inline size_t TT_size = pow(2,20);
inline static std::vector<TTentry> TT(TT_size);
inline size_t tt_index(uint64_t key) {return static_cast<size_t>(key) & (TT_size -1);}
inline bool moves_equal(const Move& a, const Move& b) {return a.from.i == b.from.i && a.from.j == b.from.j && a.to.i == b.to.i && a.to.j == b.to.j && a.promoted_to == b.promoted_to;}



int evaluate_wrt_side(board_t* board, bool is_white);

// negamax func - TODO: implement alpha-beta pruning
// the current function can infinitely loop around the same moves eg queen moving back and forth
// so we need to implement a way to detect that repeating moves leads to draws - idk how to approach, perhaps zobrist hashing will help?
int negamax(board_t* board, int depth, int alpha, int beta, bool is_white);

// search for best move using negamax func
Move search_best_move(board_t* board, int depth, bool is_white,std::unordered_map<uint64_t, int>& position_counts);

Move random_move(board_t* board,  bool is_white);
#endif