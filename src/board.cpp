#include "board.hpp"

namespace Board {
    Bitboard::Bitboard():
        white_pawns(0x0000000000ff00ULL), black_pawns(0x00ff000000000000ULL), white_knights(0x0000000000000042ULL), black_knights(0x4200000000000000ULL), white_bishops(0x0000000000000024ULL), black_bishops(0x2400000000000000ULL), white_rooks(0x0000000000000081ULL), black_rooks(0x8100000000000000ULL), white_queens(0x0000000000000008ULL), black_queens(0x0800000000000000ULL), wking_pos(4), bking_pos(60) {}
    Bitboard::Bitboard(const unsigned long long wp, const unsigned long long bp, const unsigned long long wk, const unsigned long long bk, const unsigned long long wb, const unsigned long long bb, const unsigned long long wr, const unsigned long long br, const unsigned long long wq, const unsigned long long bq, const int kingw, const int kingb):
        white_pawns(wp), black_pawns(bp), white_knights(wk), black_knights(bk), white_bishops(wb), black_bishops(bb), white_rooks(wr), black_rooks(br), white_queens(wq), black_queens(bq), wking_pos(kingw), bking_pos(kingb) {}

    BoardState::BoardState():
        pieces(Bitboard()), turn(true), ep_targ(64), caswk(true), caswq(true), casbk(true), casbq(true), hfmv(0), flmv(1) {}
    BoardState::BoardState(const Bitboard &ps, const bool t, const int et, const bool cwk, const bool cwq, const bool cbk, const bool cbq, const int half, const int full):
        pieces(ps), turn(t), ep_targ(et), caswk(cwk), caswq(cwq), casbk(cbk), casbq(cbq), hfmv(half), flmv(full) {}
    
    void Bitboard::update_board(const int orig, const int dest, const char prom) {
        const unsigned long long pieces = white_pawns | white_knights | white_bishops | white_rooks | white_queens | black_pawns | black_knights | black_bishops | black_rooks | black_queens;
        const bool is_piece = pieces & (1ULL << dest);
        white_pawns &= ~(1ULL << dest);
        white_knights &= ~(1ULL << dest);
        white_bishops &= ~(1ULL << dest);
        white_rooks &= ~(1ULL << dest);
        white_queens &= ~(1ULL << dest);
        black_pawns &= ~(1ULL << dest);
        black_knights &= ~(1ULL << dest);
        black_bishops &= ~(1ULL << dest);
        black_rooks &= ~(1ULL << dest);
        black_queens &= ~(1ULL << dest);
        
        if (white_pawns & (1ULL << orig)) {
            white_pawns &= ~(1ULL << orig);
            if (!is_piece && (dest - orig) & 0b111) {
                black_pawns &= ~(1ULL << (dest - 8));
            }
            if (Helper::rank(dest) == 7) {
                switch (prom) {
                    case 'N':
                        white_knights |= (1ULL << dest);
                        break;
                    case 'B':
                        white_bishops |= (1ULL << dest);
                        break;
                    case 'R':
                        white_rooks |= (1ULL << dest);
                        break;
                    default: // case 'Q'
                        white_queens |= (1ULL << dest);
                        break;
                }
            } else {
                white_pawns |= (1ULL << dest);
            }
        } else if (black_pawns & (1ULL << orig)) {
            black_pawns &= ~(1ULL << orig);
            if (!is_piece && (dest - orig) & 0b111) {
                white_pawns &= ~(1ULL << (dest + 8));
            }
            if (!Helper::rank(dest)) {
                switch (prom) {
                    case 'N':
                        black_knights |= (1ULL << dest);
                        break;
                    case 'B':
                        black_bishops |= (1ULL << dest);
                        break;
                    case 'R':
                        black_rooks |= (1ULL << dest);
                        break;
                    default: // case 'Q'
                        black_queens |= (1ULL << dest);
                        break;
                }
            } else {
                black_pawns |= (1ULL << dest);
            }
        } else if (white_knights & (1ULL << orig)) {
            white_knights &= ~(1ULL << orig);
            white_knights |= (1ULL << dest);
        } else if (black_knights & (1ULL << orig)) {
            black_knights &= ~(1ULL << orig);
            black_knights |= (1ULL << dest);
        } else if (white_bishops & (1ULL << orig)) {
            white_bishops &= ~(1ULL << orig);
            white_bishops |= (1ULL << dest);
        } else if (black_bishops & (1ULL << orig)) {
            black_bishops &= ~(1ULL << orig);
            black_bishops |= (1ULL << dest);
        } else if (white_rooks & (1ULL << orig)) {
            white_rooks &= ~(1ULL << orig);
            white_rooks |= (1ULL << dest);
        } else if (black_rooks & (1ULL << orig)) {
            black_rooks &= ~(1ULL << orig);
            black_rooks |= (1ULL << dest);
        } else if (white_queens & (1ULL << orig)) {
            white_queens &= ~(1ULL << orig);
            white_queens |= (1ULL << dest);
        } else if (black_queens & (1ULL << orig)) {
            black_queens &= ~(1ULL << orig);
            black_queens |= (1ULL << dest);
        } else if (orig == wking_pos) {
            wking_pos = dest;
            if (orig - dest == 2) {
                white_rooks &= ~1ULL; // 2^0
                white_rooks |= 8ULL; // 2^3
            } else if (dest - orig == 2) {
                white_rooks &= ~128ULL; // 2^7
                white_rooks |= 32ULL; // 2^5
            }
        } else if (orig == bking_pos) {
            bking_pos = dest;
            if (orig - dest == 2) {
                black_rooks &= ~72057594037927936ULL; // 2^56
                black_rooks |= 576460752303423488ULL; // 2^59
            } else if (dest - orig == 2) {
                black_rooks &= ~9223372036854775808ULL; // 2^63
                black_rooks |= 2305843009213693952ULL; // 2^61
            }
        }
    }

    void BoardState::update_state(const int orig, const int dest, const char prom) {
        const unsigned long long ps = pieces.white_pawns | pieces.white_knights | pieces.white_bishops | pieces.white_rooks | pieces.white_queens | pieces.black_pawns | pieces.black_knights | pieces.black_bishops | pieces.black_rooks | pieces.black_queens;
        const bool is_piece = ps & (1ULL << dest);
        if (is_piece) {
            if (!dest) {
                caswq = false;
            } else if (dest == 7) {
                caswk = false;
            } else if (dest == 56) {
                casbq = false;
            } else if (dest == 63) {
                casbk = false;
            }
        }
        if (turn) {
            ++flmv;
        }
        turn = !turn;
        ++hfmv;
        if (is_piece) {
            hfmv = 0;
        }
        ep_targ = 64;

        pieces.white_pawns &= ~(1ULL << dest);
        pieces.white_knights &= ~(1ULL << dest);
        pieces.white_bishops &= ~(1ULL << dest);
        pieces.white_rooks &= ~(1ULL << dest);
        pieces.white_queens &= ~(1ULL << dest);
        pieces.black_pawns &= ~(1ULL << dest);
        pieces.black_knights &= ~(1ULL << dest);
        pieces.black_bishops &= ~(1ULL << dest);
        pieces.black_rooks &= ~(1ULL << dest);
        pieces.black_queens &= ~(1ULL << dest);
        
        if (pieces.white_pawns & (1ULL << orig)) {
            pieces.white_pawns &= ~(1ULL << orig);
            if (!is_piece && (dest - orig) & 0b111) {
                pieces.black_pawns &= ~(1ULL << (dest - 8));
            }
            if (Helper::rank(dest) == 7) {
                switch (prom) {
                    case 'N':
                        pieces.white_knights |= (1ULL << dest);
                        break;
                    case 'B':
                        pieces.white_bishops |= (1ULL << dest);
                        break;
                    case 'R':
                        pieces.white_rooks |= (1ULL << dest);
                        break;
                    default: // case 'Q'
                        pieces.white_queens |= (1ULL << dest);
                        break;
                }
            } else {
                pieces.white_pawns |= (1ULL << dest);
            }
            if (dest - orig == 16) {
                ep_targ = orig + 8;
            }
            hfmv = 0;
        } else if (pieces.black_pawns & (1ULL << orig)) {
            pieces.black_pawns &= ~(1ULL << orig);
            if (!is_piece && (dest - orig) & 0b111) {
                pieces.white_pawns &= ~(1ULL << (dest + 8));
            }
            if (!Helper::rank(dest)) {
                switch (prom) {
                    case 'N':
                        pieces.black_knights |= (1ULL << dest);
                        break;
                    case 'B':
                        pieces.black_bishops |= (1ULL << dest);
                        break;
                    case 'R':
                        pieces.black_rooks |= (1ULL << dest);
                        break;
                    default: // case 'Q'
                        pieces.black_queens |= (1ULL << dest);
                        break;
                }
            } else {
                pieces.black_pawns |= (1ULL << dest);
            }
            if (orig - dest == 16) {
                ep_targ = dest + 8;
            }
            hfmv = 0;
        } else if (pieces.white_knights & (1ULL << orig)) {
            pieces.white_knights &= ~(1ULL << orig);
            pieces.white_knights |= (1ULL << dest);
        } else if (pieces.black_knights & (1ULL << orig)) {
            pieces.black_knights &= ~(1ULL << orig);
            pieces.black_knights |= (1ULL << dest);
        } else if (pieces.white_bishops & (1ULL << orig)) {
            pieces.white_bishops &= ~(1ULL << orig);
            pieces.white_bishops |= (1ULL << dest);
        } else if (pieces.black_bishops & (1ULL << orig)) {
            pieces.black_bishops &= ~(1ULL << orig);
            pieces.black_bishops |= (1ULL << dest);
        } else if (pieces.white_rooks & (1ULL << orig)) {
            pieces.white_rooks &= ~(1ULL << orig);
            pieces.white_rooks |= (1ULL << dest);
            if (!orig) {
                caswq = false;
            } else if (orig == 7) {
                caswk = false;
            }
        } else if (pieces.black_rooks & (1ULL << orig)) {
            pieces.black_rooks &= ~(1ULL << orig);
            pieces.black_rooks |= (1ULL << dest);
            if (orig == 56) {
                casbq = false;
            } else if (orig == 63) {
                casbk = false;
            }
        } else if (pieces.white_queens & (1ULL << orig)) {
            pieces.white_queens &= ~(1ULL << orig);
            pieces.white_queens |= (1ULL << dest);
        } else if (pieces.black_queens & (1ULL << orig)) {
            pieces.black_queens &= ~(1ULL << orig);
            pieces.black_queens |= (1ULL << dest);
        } else if (orig == pieces.wking_pos) {
            pieces.wking_pos = dest;
            if (orig - dest == 2) {
                pieces.white_rooks &= ~1ULL; // 2^0
                pieces.white_rooks |= 8ULL; // 2^3
                caswk = false;
                caswq = false;
            } else if (dest - orig == 2) {
                pieces.white_rooks &= ~128ULL; // 2^7
                pieces.white_rooks |= 32ULL; // 2^5
                caswk = false;
                caswq = false;
            }
        } else if (orig == pieces.bking_pos) {
            pieces.bking_pos = dest;
            if (orig - dest == 2) {
                pieces.black_rooks &= ~72057594037927936ULL; // 2^56
                pieces.black_rooks |= 576460752303423488ULL; // 2^59
                casbk = false;
                casbq = false;
            } else if (dest - orig == 2) {
                pieces.black_rooks &= ~9223372036854775808ULL; // 2^63
                pieces.black_rooks |= 2305843009213693952ULL; // 2^61
                casbk = false;
                casbq = false;
            }
        }
    }
} // namespace Board