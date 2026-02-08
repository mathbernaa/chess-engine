#include "zobrist.h"

uint64_t Zobrist::piece[2][6][64];
uint64_t Zobrist::who;
uint64_t Zobrist::castle[16];
uint64_t Zobrist::ep_file[8];

//using the splitmix64 algorithm to get a 64-bit random number
static uint64_t splitmix64(uint64_t &x) {
    uint64_t z = (x += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return z ^ (z >> 31);
}

//initialising our hashing table:
void Zobrist::init(uint64_t seed){
    uint64_t x = seed;
    for (int c = 0; c < 2; ++c)
        for (int p = 0; p < 6; ++p)
            for (int s = 0; s < 64; ++s)
                piece[c][p][s] = splitmix64(x);
    who = splitmix64(x);
    for (int r = 0; r < 16; ++r)
        castle[r] = splitmix64(x);

    for (int f = 0; f < 8; ++f)
        ep_file[f] = splitmix64(x);
}