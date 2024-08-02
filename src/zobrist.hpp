#ifndef ZOBRIST_HPP
#define ZOBRIST_HPP

#include "helper.hpp"
#include "board.hpp"

namespace Hash {
    extern __int128_t* components;
    
    extern const __int128_t x0;
    extern const __int128_t m;

    template<class T> T blum_blum_shub(T seed, T mod);

    void init();
    __int128_t zobrist(Board::BoardState bs);
} // namespace Hash

#endif //ZOBRIST_HPP