#include "eval.hpp"

namespace Eval {
    const int Wpawn_table[8][8]   = {{    0,     0,     0,     0,     0,     0,     0,     0},
                                     {  400,   400,   400,   400,   400,   400,   400,   400},
                                     {  250,   250,   250,   250,   250,   250,   250,   250},
                                     {  100,   100,   100,   100,   100,   100,   100,   100},
                                     {   50,    50,    50,    50,    50,    50,    50,    50},
                                     {   20,    20,    20,    20,    20,    20,    20,    20},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0}};
    const int Wknight_table[8][8] = {{ -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500}};
    const int Wbishop_table[8][8] = {{    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {   25,     0,     0,     0,     0,     0,     0,    25},
                                     {    0,    75,    30,     0,     0,    30,    75,     0},
                                     {  -50,   100,    50,     0,     0,    50,   100,   -50},
                                     { -100,   -50,     0,     0,     0,     0,   -50,  -100}};
    const int Wrook_table[8][8]   = {{   25,    50,    50,    50,    50,    50,    50,    25},
                                     {  275,   250,   250,   250,   250,   250,   250,   275},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {  -50,   -10,     0,   100,   100,     0,   -10,    -5}};
    const int Wqueen_table[8][8]  = {{  -50,   -30,   -20,     0,     0,   -20,   -30,   -50},
                                     {  -30,   -10,     0,     5,     5,     0,   -10,   -30},
                                     {    0,     0,    10,    20,    20,    10,     0,     0},
                                     {    0,     5,    20,    35,    35,    20,     5,     0},
                                     {    0,     5,    20,    35,    35,    20,     5,     0},
                                     {    0,    25,    10,    20,    20,    15,     0,     0},
                                     {  -30,   -10,    20,     5,     5,     0,   -10,   -30},
                                     {  -50,   -30,   -20,     0,     0,   -20,   -30,   -50}};
    const int Wking_table_a[8][8] = {{-1100,  -900,  -900,  -900,  -900,  -900,  -900, -1100},
                                     { -500,  -600,  -800,  -875,  -875,  -800,  -600,  -500},
                                     { -400,  -375,  -750,  -850,  -850,  -750,  -375,  -400},
                                     { -475,  -290,  -500,  -700,  -700,  -500,  -290,  -475},
                                     { -175,  -270,  -300,  -450,  -400,  -300,  -270,  -175},
                                     {  -50,   -75,  -200,  -350,  -300,  -200,   -75,   -50},
                                     {  150,   200,     0,   -70,   -80,     0,   200,   150},
                                     {  200,   500,   100,   -60,     0,   100,   500,   200}};
    const int Wking_table_b[8][8] = {{ -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500}};

    const int Bpawn_table[8][8]   = {{    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {   20,    20,    20,    20,    20,    20,    20,    20},
                                     {   50,    50,    50,    50,    50,    50,    50,    50},
                                     {  100,   100,   100,   100,   100,   100,   100,   100},
                                     {  250,   250,   250,   250,   250,   250,   250,   250},
                                     {  400,   400,   400,   400,   400,   400,   400,   400},
                                     {    0,     0,     0,     0,     0,     0,     0,     0}};
    const int Bknight_table[8][8] = {{ -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500}};
    const int Bbishop_table[8][8] = {{ -100,   -50,     0,     0,     0,     0,   -50,  -100},
                                     {  -50,   100,    50,     0,     0,    50,   100,   -50},
                                     {    0,    75,    30,     0,     0,    30,    75,     0},
                                     {   25,     0,     0,     0,     0,     0,     0,    25},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0}};
    const int Brook_table[8][8]   = {{  -50,   -10,     0,   100,   100,     0,   -10,    -5},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0  ,   0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {    0,     0,     0,     0,     0,     0,     0,     0},
                                     {  275,   250,   250,   250,   250,   250,   250,   275},
                                     {   25,    50,    50,    50,    50,    50,    50,    25}};
    const int Bqueen_table[8][8]  = {{  -50,   -30,   -20,     0,     0,   -20,   -30,   -50},
                                     {  -30,   -10,     0,     5,     5,    20,   -10,   -30},
                                     {    0,     0,    15,    20,    20,    10,    25,     0},
                                     {    0,     5,    20,    35,    35,    20,     5,     0},
                                     {    0,     5,    20,    35,    35,    20,     5,     0},
                                     {    0,     0,    10,    20,    20,    10,     0,     0},
                                     {  -30,   -10,     0,     5,     5,     0,   -10,   -30},
                                     {  -50,   -30,   -20,     0,     0,   -20,   -30,   -50}};
    const int Bking_table_a[8][8] = {{  200,   500,   100,     0,   -60,   100,   500,   200},
                                     {  150,   200,     0,   -80,   -70,     0,   200,   150},
                                     {  -50,   -75,  -200,  -300,  -350,  -200,   -75,   -50},
                                     { -175,  -270,  -300,  -400,  -450,  -300,  -270,  -175},
                                     { -475,  -290,  -500,  -700,  -700,  -500,  -290,  -475},
                                     { -400,  -375,  -750,  -850,  -850,  -750,  -375,  -400},
                                     { -500,  -600,  -800,  -875,  -875,  -800,  -600,  -500},
                                     {-1100,  -900,  -900,  -900,  -900,  -900,  -900, -1100}};
    const int Bking_table_b[8][8] = {{ -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -150,    50,   200,   350,   350,   200,    50,  -150},
                                     { -200,     0,   100,   200,   200,   100,     0,  -200},
                                     { -300,  -100,     0,    50,    50,     0,  -100,  -300},
                                     { -500,  -300,  -200,  -150,  -150,  -200,  -300,  -500}};

    int piece_millipawn(const Board::Bitboard &bo) {
        int mp = 0;
        mp += 1000 * __builtin_popcountll(bo.white_pawns);
        mp -= 1000 * __builtin_popcountll(bo.black_pawns);
        mp += 3000 * __builtin_popcountll(bo.white_knights);
        mp -= 3000 * __builtin_popcountll(bo.black_knights);
        mp += 3100 * __builtin_popcountll(bo.white_bishops);
        mp -= 3100 * __builtin_popcountll(bo.black_bishops);
        mp += 4900 * __builtin_popcountll(bo.white_rooks);
        mp -= 4900 * __builtin_popcountll(bo.black_rooks);
        mp += 9500 * __builtin_popcountll(bo.white_queens);
        mp -= 9500 * __builtin_popcountll(bo.black_queens);
        return mp;
    }
    int posit_millipawn(const Board::Bitboard &bo) {
        int mp = 0;
        const unsigned long long rel_piece_locs = bo.white_pawns | bo.white_knights | bo.white_bishops | bo.white_rooks | bo.white_queens | bo.black_pawns | bo.black_knights | bo.black_bishops | bo.black_rooks | bo.black_queens;
        const int num = __builtin_popcountll(rel_piece_locs);
        const int result_w = num * Wking_table_a [7 - Helper::rank(bo.wking_pos)][Helper::file(bo.wking_pos)] + (30 - num) * Wking_table_b [7 - Helper::rank(bo.wking_pos)][Helper::file(bo.wking_pos)];
        const int result_b = num * Bking_table_a [7 - Helper::rank(bo.bking_pos)][Helper::file(bo.bking_pos)] + (30 - num) * Bking_table_b [7 - Helper::rank(bo.bking_pos)][Helper::file(bo.bking_pos)];
        mp += std::lround(static_cast<double>(result_w) / 30.0);
        mp -= std::lround(static_cast<double>(result_b) / 30.0);
        for (int i = 0; i < 64; ++i) {
            if (~rel_piece_locs & (1ULL << i)) {
                break;
            } else if (bo.white_pawns & (1ULL << i)) {
                mp += Wpawn_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.black_pawns & (1ULL << i)) {
                mp -= Bpawn_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.white_knights & (1ULL << i)) {
                mp += Wknight_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.black_knights & (1ULL << i)) {
                mp -= Bknight_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.white_bishops & (1ULL << i)) {
                mp += Wbishop_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.black_bishops & (1ULL << i)) {
                mp -= Bbishop_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.white_rooks & (1ULL << i)) {
                mp += Wrook_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.black_rooks & (1ULL << i)) {
                mp -= Brook_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.white_queens & (1ULL << i)) {
                mp += Wqueen_table [7 - Helper::rank(i)][Helper::file(i)];
            } else if (bo.black_queens & (1ULL << i)) {
                mp -= Bqueen_table [7 - Helper::rank(i)][Helper::file(i)];
            }
        }
        return mp;
    }
    int activ_millipawn(Board::BoardState bs) {
        const int mp_turn = static_cast<int>(Move::generate_moves(bs).size());
        bs.turn = !bs.turn;
        const int mp_oppo = static_cast<int>(Move::generate_moves(bs).size());
        const int mp = ((bs.turn) ? -75 : 75) * (mp_turn - mp_oppo);
        return mp;
    }
    int total_millipawn(const Board::BoardState &bs) {
        switch (const auto [first, second] = Conclusion::is_over(bs); first) {
            case 1:
                return INT_MAX;
            case -1:
                return INT_MIN;
            default: // case 0
                if (second == "ONGOING") {
                    return piece_millipawn(bs.pieces) + posit_millipawn(bs.pieces) + activ_millipawn(bs);
                } else {
                    return 0;
                }
        }
    }
} // namespace Eval