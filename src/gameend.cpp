#include "gameend.hpp"

namespace Conclusion {
    std::pair<int, std::string> is_over(Board::BoardState bs) {
        /** OUTPUT:
         * First output value is the score (+1, 0, -1).
         * Second output value is the type (CHECKMATE, STALEMATE, INSUFF_MATERIAL, MOV_75, ONGOING).
         */

        if (bs.hfmv == 150) {
            return std::pair(0, "MOV_75");
        }
        if (!__builtin_popcountll(bs.pieces.white_pawns | bs.pieces.black_pawns | bs.pieces.white_rooks | bs.pieces.black_rooks | bs.pieces.white_queens | bs.pieces.black_queens)) {
            if (!__builtin_popcountll(bs.pieces.white_knights | bs.pieces.black_knights | bs.pieces.white_bishops) && __builtin_popcountll(bs.pieces.black_bishops) < 2) {
                return std::pair(0, "INSUFF_MATERIAL");
            }
            if (!__builtin_popcountll(bs.pieces.white_knights | bs.pieces.black_knights | bs.pieces.black_bishops) && __builtin_popcountll(bs.pieces.white_bishops) == 1) {
                return std::pair(0, "INSUFF_MATERIAL");
            }
            if (!__builtin_popcountll(bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.black_bishops) && __builtin_popcountll(bs.pieces.black_knights) == 1) {
                return std::pair(0, "INSUFF_MATERIAL");
            }
            if (!__builtin_popcountll(bs.pieces.black_knights | bs.pieces.white_bishops | bs.pieces.black_bishops) && __builtin_popcountll(bs.pieces.white_knights) == 1) {
                return std::pair(0, "INSUFF_MATERIAL");
            }
            if (!__builtin_popcountll(bs.pieces.white_knights | bs.pieces.black_knights) && __builtin_popcountll(bs.pieces.white_bishops) == 1 && __builtin_popcountll(bs.pieces.black_bishops) == 1) {
                if (!((Helper::file(__builtin_ctzll(bs.pieces.white_bishops)) + Helper::rank(__builtin_ctzll(bs.pieces.white_bishops)) - Helper::file(__builtin_ctzll(bs.pieces.black_bishops)) - Helper::rank(__builtin_ctzll(bs.pieces.black_bishops))) & 1)) {
                    return std::pair(0, "INSUFF_MATERIAL");
                }
            }
        }
        int move_num = Move::generate_moves(bs).size();
        if (!move_num) {
            if (Move::Check::is_check(bs)) {
                return std::pair((bs.turn) ? -1 : 1, "CHECKMATE");
            } else {
                return std::pair(0, "STALEMATE");
            }
        }

        return std::pair(0, "ONGOING");
    }
} // namespace Conclusion