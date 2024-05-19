#ifndef BITBOARDS_HPP_
#define BITBOARDS_HPP_

#include "helper.hpp"

namespace Board {
    class Bitboard {
    public:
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

        void update_board(int orig, int dest, char prom);
    };

    class BoardState {
    public:
        Bitboard pieces;
        bool turn;
        int ep_targ; // NULL -> 64.
        bool caswk;
        bool caswq;
        bool casbk;
        bool casbq;
        int hfmv;
        int flmv;

        BoardState();
        BoardState(const Bitboard &ps, bool t, int et, bool cwk, bool cwq, bool cbk, bool cbq, int half, int full);
        
        void update_state(int orig, int dest, char prom);
    };
} // namespace Board

#endif // #ifndef BITBOARDS_HPP_