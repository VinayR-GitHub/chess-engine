#include "bitboards.hpp"

namespace Board {
    Bitboard::Bitboard()
        : white_pawns(0x0000000000ff00LL), black_pawns(0x00ff000000000000LL), white_knights(0x0000000000000042LL), black_knights(0x4200000000000000LL), white_bishops(0x0000000000000024LL), black_bishops(0x2400000000000000LL), white_rooks(0x0000000000000081LL), black_rooks(0x8100000000000000LL), white_queens(0x0000000000000008LL), black_queens(0x0800000000000000LL), wking_pos(4), bking_pos(60) {}
    const Bitboard base_board = Bitboard();

    Bitboard::Bitboard(unsigned long long wp, unsigned long long bp, unsigned long long wk, unsigned long long bk, unsigned long long wb, unsigned long long bb, unsigned long long wr, unsigned long long br, unsigned long long wq, unsigned long long bq, int kingw, int kingb)
        : white_pawns(wp), black_pawns(bp), white_knights(wk), black_knights(bk), white_bishops(wb), black_bishops(bb), white_rooks(wr), black_rooks(br), white_queens(wq), black_queens(bq), wking_pos(kingw), bking_pos(kingb) {}

    BoardState::BoardState()
        : pieces(base_board), turn(true), ep_targ(64), caswk(true), caswq(true), casbk(true), casbq(true) {}
    
    BoardState::BoardState(Bitboard ps, bool t, int et, bool cwk, bool cwq, bool cbk, bool cbq)
        : pieces(ps), turn(t), ep_targ(et), caswk(cwk), caswq(cwq), casbk(cbk), casbq(cbq) {}
} // namespace Board