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
        Bitboard(unsigned long long wp, unsigned long long bp, unsigned long long wk, unsigned long long bk, unsigned long long wb, unsigned long long bb, unsigned long long wr, unsigned long long br, unsigned long long wq, unsigned long long bq, int kingw, int kingb);
    };
} // namespace Bitboard

#endif // #ifndef BITBOARDS_HPP_