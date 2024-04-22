#ifndef BITBOARDS_HPP_
#define BITBOARDS_HPP_

#include "helper.hpp"

namespace Board {
    class Bitboard {
        unsigned long long white_pawns;
        unsigned long long black_pawns;
        unsigned long long white_knights;
        unsigned long long black_knights;
        unsigned long long white_bishops;
        unsigned long long black_bishops;
        unsigned long long white_rooks;
        unsigned long long black_rooks;
        unsigned long long white_queens;
        unsigned long long black_queens;
        int wking_pos;
        int bking_pos;

        Bitboard();
        Bitboard(int wp, int bp, int wk, int bk, int wb, int bb, int wr, int br, int wq, int bq, int kingw, int kingb);
    };
} // namespace Bitboard

#endif // #ifndef BITBOARDS_HPP_