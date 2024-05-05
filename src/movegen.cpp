#include "movegen.hpp"

namespace Move {
    namespace Check {
        bool is_check(Board::BoardState bs) {
            int king_pos;
            int file;
            int rank;
            // Pawns
            if (bs.turn) {
                king_pos = bs.pieces.wking_pos;
                file = Helper::file(king_pos);
                rank = Helper::rank(king_pos);
                if (rank != 7) {
                    if (bs.pieces.black_pawns & (1LL << (king_pos + 7) | 1LL << (king_pos + 9))) {
                        return true;
                    }
                }
            } else {
                king_pos = bs.pieces.bking_pos;
                file = Helper::file(king_pos);
                rank = Helper::rank(king_pos);
                if (rank) {
                    if (bs.pieces.white_pawns & (1LL << (king_pos - 7) | 1LL << (king_pos - 9))) {
                        return true;
                    }
                }
            }

            // Knights
            unsigned long long knight_mask = 0LL;
            if (rank < 7 && file < 6) {
                knight_mask |= (1LL << (king_pos + 10));
            }
            if (rank < 6 && file < 7) {
                knight_mask |= (1LL << (king_pos + 17));
            }
            if (rank < 6 && file) {
                knight_mask |= (1LL << (king_pos + 15));
            }
            if (rank < 7 && file > 1) {
                knight_mask |= (1LL << (king_pos + 6));
            }
            if (rank && file > 1) {
                knight_mask |= (1LL << (king_pos - 10));
            }
            if (rank > 1 && file) {
                knight_mask |= (1LL << (king_pos - 17));
            }
            if (rank > 1 && file < 7) {
                knight_mask |= (1LL << (king_pos - 15));
            }
            if (rank && file < 6) {
                knight_mask |= (1LL << (king_pos - 6));
            }
            if (knight_mask & ((bs.turn) ? bs.pieces.black_knights : bs.pieces.white_knights)) {
                return true;
            }

            // Orthogonal Sliders
            unsigned long long orthb_mask = bs.pieces.white_pawns | bs.pieces.black_pawns | bs.pieces.white_knights | bs.pieces.black_knights | bs.pieces.white_bishops | bs.pieces.black_bishops;
            unsigned long long ortha_mask = 0LL;
            if (bs.turn) {
                orthb_mask |= bs.pieces.white_rooks;
                orthb_mask |= bs.pieces.white_queens;
                orthb_mask |= (1LL << bs.pieces.bking_pos);
                ortha_mask |= bs.pieces.black_rooks;
                ortha_mask |= bs.pieces.black_queens;
            } else {
                orthb_mask |= bs.pieces.black_rooks;
                orthb_mask |= bs.pieces.black_queens;
                orthb_mask |= (1LL << bs.pieces.wking_pos);
                ortha_mask |= bs.pieces.white_rooks;
                ortha_mask |= bs.pieces.white_queens;
            }
            for (int i = file - 1; i > -1; --i) {
                if (ortha_mask & (1LL << Helper::pos(i, rank))) {
                    return true;
                }
                if (orthb_mask & (1LL << Helper::pos(i, rank))) {
                    break;
                }
            }
            for (int i = file + 1; i < 8; ++i) {
                if (ortha_mask & (1LL << Helper::pos(i, rank))) {
                    return true;
                }
                if (orthb_mask & (1LL << Helper::pos(i, rank))) {
                    break;
                }
            }
            for (int j = rank - 1; j > -1; --j) {
                if (ortha_mask & (1LL << Helper::pos(file, j))) {
                    return true;
                }
                if (orthb_mask & (1LL << Helper::pos(file, j))) {
                    break;
                }
            }
            for (int j = rank + 1; j < 8; ++j) {
                if (ortha_mask & (1LL << Helper::pos(file, j))) {
                    return true;
                }
                if (orthb_mask & (1LL << Helper::pos(file, j))) {
                    break;
                }
            }

            // Diagonal Sliders
            unsigned long long diagb_mask = bs.pieces.white_pawns | bs.pieces.black_pawns | bs.pieces.white_knights | bs.pieces.black_knights | bs.pieces.white_rooks | bs.pieces.black_rooks;
            unsigned long long diaga_mask = 0LL;
            if (bs.turn) {
                diagb_mask |= bs.pieces.white_bishops;
                diagb_mask |= bs.pieces.white_queens;
                diagb_mask |= (1LL << bs.pieces.bking_pos);
                diaga_mask |= bs.pieces.black_bishops;
                diaga_mask |= bs.pieces.black_queens;
            } else {
                diagb_mask |= bs.pieces.black_bishops;
                diagb_mask |= bs.pieces.black_queens;
                diagb_mask |= (1LL << bs.pieces.wking_pos);
                diaga_mask |= bs.pieces.white_bishops;
                diaga_mask |= bs.pieces.white_queens;
            }
            for (int i = 0; i < std::min(rank, file); ++i) {
                if (diaga_mask & (1LL << (king_pos - 9 * i))) {
                    return true;
                }
                if (diagb_mask & (1LL << (king_pos - 9 * i))) {
                    break;
                }
            }
            for (int i = 0; i < std::min(7 - file, 7 - rank); ++i) {
                if (diaga_mask & (1LL << (king_pos + 9 * i))) {
                    return true;
                }
                if (diagb_mask & (1LL << (king_pos + 9 * i))) {
                    break;
                }
            }
            for (int i = 0; i < std::min(7 - file, rank); ++i) {
                if (diaga_mask & (1LL << (king_pos - 7 * i))) {
                    return true;
                }
                if (diagb_mask & (1LL << (king_pos - 7 * i))) {
                    break;
                }
            }
            for (int i = 0; i < std::min(file, 7 - rank); ++i) {
                if (diaga_mask & (1LL << (king_pos + 7 * i))) {
                    return true;
                }
                if (diagb_mask & (1LL << (king_pos + 7 * i))) {
                    break;
                }
            }
            
            return false;
        }
    } // namespace Check
    std::vector<std::pair<int, int>> generate_moves(Board::BoardState bs) {
        //
    }
} // namespace Move