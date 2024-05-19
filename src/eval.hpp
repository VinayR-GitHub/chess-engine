#ifndef EVAL_HPP_
#define EVAL_HPP_

#include "helper.hpp"
#include "board.hpp"
#include "movegen.hpp"
#include "gameend.hpp"
#include <array>
#include <cmath>
#include <climits>

namespace Eval {
    extern const int Wpawn_table[8][8];
    extern const int Wknight_table[8][8];
    extern const int Wbishop_table[8][8];
    extern const int Wrook_table[8][8];
    extern const int Wqueen_table[8][8];
    extern const int Wking_table_a[8][8];
    extern const int Wking_table_b[8][8];

    extern const int Bpawn_table[8][8];
    extern const int Bknight_table[8][8];
    extern const int Bbishop_table[8][8];
    extern const int Brook_table[8][8];
    extern const int Bqueen_table[8][8];
    extern const int Bking_table_a[8][8];
    extern const int Bking_table_b[8][8];

    int piece_millipawn(const Board::Bitboard &bo);
    int posit_millipawn(const Board::Bitboard &bo);
    int activ_millipawn(Board::BoardState bs);
    int total_millipawn(const Board::BoardState &bs);
} // namespace Eval

#endif // #ifndef EVAL_HPP_