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
                    if ((bs.pieces.black_pawns & (1ULL << (king_pos + 7)) && Helper::file(king_pos)) || (bs.pieces.black_pawns & (1ULL << (king_pos + 9)) && Helper::file(king_pos) != 7)) {
                        return true;
                    }
                }
            } else {
                king_pos = bs.pieces.bking_pos;
                file = Helper::file(king_pos);
                rank = Helper::rank(king_pos);
                if (rank) {
                    if ((bs.pieces.white_pawns & (1ULL << (king_pos - 7)) && Helper::file(king_pos) != 7) || (bs.pieces.white_pawns & (1ULL << (king_pos - 9)) && Helper::file(king_pos))) {
                        return true;
                    }
                }
            }

            // Knights
            unsigned long long knight_mask = 0ULL;
            if (rank < 7 && file < 6) {
                knight_mask |= (1ULL << (king_pos + 10));
            }
            if (rank < 6 && file < 7) {
                knight_mask |= (1ULL << (king_pos + 17));
            }
            if (rank < 6 && file) {
                knight_mask |= (1ULL << (king_pos + 15));
            }
            if (rank < 7 && file > 1) {
                knight_mask |= (1ULL << (king_pos + 6));
            }
            if (rank && file > 1) {
                knight_mask |= (1ULL << (king_pos - 10));
            }
            if (rank > 1 && file) {
                knight_mask |= (1ULL << (king_pos - 17));
            }
            if (rank > 1 && file < 7) {
                knight_mask |= (1ULL << (king_pos - 15));
            }
            if (rank && file < 6) {
                knight_mask |= (1ULL << (king_pos - 6));
            }
            if (knight_mask & ((bs.turn) ? bs.pieces.black_knights : bs.pieces.white_knights)) {
                return true;
            }

            // Orthogonal Sliders
            unsigned long long orthb_mask = bs.pieces.white_pawns | bs.pieces.black_pawns | bs.pieces.white_knights | bs.pieces.black_knights | bs.pieces.white_bishops | bs.pieces.black_bishops;
            unsigned long long ortha_mask = 0ULL;
            if (bs.turn) {
                orthb_mask |= bs.pieces.white_rooks;
                orthb_mask |= bs.pieces.white_queens;
                orthb_mask |= (1ULL << bs.pieces.bking_pos);
                ortha_mask |= bs.pieces.black_rooks;
                ortha_mask |= bs.pieces.black_queens;
            } else {
                orthb_mask |= bs.pieces.black_rooks;
                orthb_mask |= bs.pieces.black_queens;
                orthb_mask |= (1ULL << bs.pieces.wking_pos);
                ortha_mask |= bs.pieces.white_rooks;
                ortha_mask |= bs.pieces.white_queens;
            }
            for (int i = file - 1; i > -1; --i) {
                if (ortha_mask & (1ULL << Helper::pos(i, rank))) {
                    return true;
                }
                if (orthb_mask & (1ULL << Helper::pos(i, rank))) {
                    break;
                }
            }
            for (int i = file + 1; i < 8; ++i) {
                if (ortha_mask & (1ULL << Helper::pos(i, rank))) {
                    return true;
                }
                if (orthb_mask & (1ULL << Helper::pos(i, rank))) {
                    break;
                }
            }
            for (int j = rank - 1; j > -1; --j) {
                if (ortha_mask & (1ULL << Helper::pos(file, j))) {
                    return true;
                }
                if (orthb_mask & (1ULL << Helper::pos(file, j))) {
                    break;
                }
            }
            for (int j = rank + 1; j < 8; ++j) {
                if (ortha_mask & (1ULL << Helper::pos(file, j))) {
                    return true;
                }
                if (orthb_mask & (1ULL << Helper::pos(file, j))) {
                    break;
                }
            }

            // Diagonal Sliders
            unsigned long long diagb_mask = bs.pieces.white_pawns | bs.pieces.black_pawns | bs.pieces.white_knights | bs.pieces.black_knights | bs.pieces.white_rooks | bs.pieces.black_rooks;
            unsigned long long diaga_mask = 0ULL;
            if (bs.turn) {
                diagb_mask |= bs.pieces.white_bishops;
                diagb_mask |= bs.pieces.white_queens;
                diagb_mask |= (1ULL << bs.pieces.bking_pos);
                diaga_mask |= bs.pieces.black_bishops;
                diaga_mask |= bs.pieces.black_queens;
            } else {
                diagb_mask |= bs.pieces.black_bishops;
                diagb_mask |= bs.pieces.black_queens;
                diagb_mask |= (1ULL << bs.pieces.wking_pos);
                diaga_mask |= bs.pieces.white_bishops;
                diaga_mask |= bs.pieces.white_queens;
            }
            for (int i = 0; i < std::min(rank, file); ++i) {
                if (diaga_mask & (1ULL << (king_pos - 9 * i - 9))) {
                    return true;
                }
                if (diagb_mask & (1ULL << (king_pos - 9 * i - 9))) {
                    break;
                }
            }
            for (int i = 0; i < std::min(7 - file, 7 - rank); ++i) {
                if (diaga_mask & (1ULL << (king_pos + 9 * i + 9))) {
                    return true;
                }
                if (diagb_mask & (1ULL << (king_pos + 9 * i + 9))) {
                    break;
                }
            }
            for (int i = 0; i < std::min(7 - file, rank); ++i) {
                if (diaga_mask & (1ULL << (king_pos - 7 * i - 7))) {
                    return true;
                }
                if (diagb_mask & (1ULL << (king_pos - 7 * i - 7))) {
                    break;
                }
            }
            for (int i = 0; i < std::min(file, 7 - rank); ++i) {
                if (diaga_mask & (1ULL << (king_pos + 7 * i + 7))) {
                    return true;
                }
                if (diagb_mask & (1ULL << (king_pos + 7 * i + 7))) {
                    break;
                }
            }

            // Kings
            if (Helper::file(bs.pieces.wking_pos) - Helper::file(bs.pieces.bking_pos) == 1 || !(Helper::file(bs.pieces.wking_pos) - Helper::file(bs.pieces.bking_pos)) || Helper::file(bs.pieces.wking_pos) - Helper::file(bs.pieces.bking_pos) == -1) {
                if (Helper::rank(bs.pieces.wking_pos) - Helper::rank(bs.pieces.bking_pos) == 1 || !(Helper::rank(bs.pieces.wking_pos) - Helper::rank(bs.pieces.bking_pos)) || Helper::rank(bs.pieces.wking_pos) - Helper::rank(bs.pieces.bking_pos) == -1) {
                    return true;
                }
            }
            
            return false;
        }
    } // namespace Check

    std::vector<std::pair<int, int>> generate_moves(Board::BoardState bs) {
        /** PROMOTION:
         * When a promotion occurs, the move requires an additional piece of information to be deduced.
         * Hence, we denote promotion to each piece by adding the number below to the ->second of a given move:
         * Knight: 0
         * Bishop: 64
         * Rook: 128
         * Queen: 192
         */

        std::vector<std::pair<int, int>> pseudo_legal_moves;
        unsigned long long piece_locs;
        unsigned long long enemies;

        if (bs.turn) {
            piece_locs = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens | (1ULL << bs.pieces.wking_pos);
            enemies = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens | (1ULL << bs.pieces.bking_pos);
            for (int pos = 0; pos < 64; ++pos) {
                if (!(piece_locs & (1ULL << pos))) {
                    continue;
                }
                int file = Helper::file(pos);
                int rank = Helper::rank(pos);
                // Pawns
                if (bs.pieces.white_pawns & (1ULL << pos)) {
                    if (!((piece_locs | enemies) & (1ULL << (pos + 8)))) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 8));
                        if (rank == 6) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 72));
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 136));
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 200));
                        }
                        if (!((piece_locs | enemies) & (1ULL << (pos + 16))) && rank == 1) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 16));
                        }
                    }
                    // Captures
                    if (enemies & (1ULL << (pos + 7)) && file) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 7));
                    }
                    if (enemies & (1ULL << (pos + 9)) && file != 7) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 9));
                    }
                    continue;
                }

                // Knights
                if (bs.pieces.white_knights & (1ULL << pos)) {
                    if (rank < 7 && file < 6) {
                        if (!(piece_locs & (1ULL << (pos + 10)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 10));
                        }
                    }
                    if (rank < 6 && file < 7) {
                        if (!(piece_locs & (1ULL << (pos + 17)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 17));
                        }
                    }
                    if (rank < 6 && file) {
                        if (!(piece_locs & (1ULL << (pos + 15)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 15));
                        }
                    }
                    if (rank < 7 && file > 1) {
                        if (!(piece_locs & (1ULL << (pos + 6)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 6));
                        }
                    }
                    if (rank && file > 1) {
                        if (!(piece_locs & (1ULL << (pos - 10)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 10));
                        }
                    }
                    if (rank > 1 && file) {
                        if (!(piece_locs & (1ULL << (pos - 17)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 17));
                        }
                    }
                    if (rank > 1 && file < 7) {
                        if (!(piece_locs & (1ULL << (pos - 15)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 15));
                        }
                    }
                    if (rank && file < 6) {
                        if (!(piece_locs & (1ULL << (pos - 6)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 6));
                        }
                    }
                    continue;
                }

                // Orthogonal Sliders
                if ((bs.pieces.white_rooks | bs.pieces.white_queens) & (1ULL << pos)) {
                    unsigned long long orthb_mask = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens | (1ULL << bs.pieces.wking_pos);
                    unsigned long long ortha_mask = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens;
                    for (int i = 0; i < file; ++i) {
                        if (orthb_mask & (1ULL << (pos - i - 1))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - i - 1));
                        if (ortha_mask & (1ULL << (pos - i - 1))) {
                            break;
                        }
                    }
                    for (int i = 0; i < 7 - file; ++i) {
                        if (orthb_mask & (1ULL << (pos + i + 1))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + i + 1));
                        if (ortha_mask & (1ULL << (pos + i + 1))) {
                            break;
                        }
                    }
                    for (int j = 0; j < rank; ++j) {
                        if (orthb_mask & (1ULL << (pos - 8 * j - 8))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 8 * j - 8));
                        if (ortha_mask & (1ULL << (pos - 8 * j - 8))) {
                            break;
                        }
                    }
                    for (int j = 0; j < 7 - rank; ++j) {
                        if (orthb_mask & (1ULL << (pos + 8 * j + 8))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 8 * j + 8));
                        if (ortha_mask & (1ULL << (pos + 8 * j + 8))) {
                            break;
                        }
                    }
                }

                // Diagonal Sliders
                if ((bs.pieces.white_bishops | bs.pieces.white_queens) & (1ULL << pos)) {
                    unsigned long long diagb_mask = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens | (1ULL << bs.pieces.wking_pos);
                    unsigned long long diaga_mask = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens;
                    for (int i = 0; i < std::min(rank, file); ++i) {
                        if (diagb_mask & (1ULL << (pos - 9 * i - 9))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 9 * i - 9));
                        if (diaga_mask & (1ULL << (pos - 9 * i - 9))) {
                            break;
                        }
                    }
                    for (int i = 0; i < std::min(7 - rank, 7 - file); ++i) {
                        if (diagb_mask & (1ULL << (pos + 9 * i + 9))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 9 * i + 9));
                        if (diaga_mask & (1ULL << (pos + 9 * i + 9))) {
                            break;
                        }
                    }
                    for (int i = 0; i < std::min(rank, 7 - file); ++i) {
                        if (diagb_mask & (1ULL << (pos - 7 * i - 7))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 7 * i - 7));
                        if (diaga_mask & (1ULL << (pos - 7 * i - 7))) {
                            break;
                        }
                    }
                    for (int i = 0; i < std::min(7 - rank, file); ++i) {
                        if (diagb_mask & (1ULL << (pos + 7 * i + 7))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 7 * i + 7));
                        if (diaga_mask & (1ULL << (pos + 7 * i + 7))) {
                            break;
                        }
                    }
                    continue;
                }
            }

            // King
            int kwfile = Helper::file(bs.pieces.wking_pos);
            int kwrank = Helper::rank(bs.pieces.wking_pos);
            if (kwfile) {
                if (!(piece_locs & (1ULL << (bs.pieces.wking_pos - 1)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos - 1));
                }
                if (kwrank) {
                    if (!(piece_locs & (1ULL << (bs.pieces.wking_pos - 9)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos - 9));
                    }
                }
            }
            if (kwrank) {
                if (!(piece_locs & (1ULL << (bs.pieces.wking_pos - 8)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos - 8));
                }
                if (kwfile < 7) {
                    if (!(piece_locs & (1ULL << (bs.pieces.wking_pos - 7)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos - 7));
                    }
                }
            }
            if (kwfile < 7) {
                if (!(piece_locs & (1ULL << (bs.pieces.wking_pos + 1)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos + 1));
                }
                if (kwrank < 7) {
                    if (!(piece_locs & (1ULL << (bs.pieces.wking_pos + 9)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos + 9));
                    }
                }
            }
            if (kwrank < 7) {
                if (!(piece_locs & (1ULL << (bs.pieces.wking_pos + 8)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos + 8));
                }
                if (kwfile) {
                    if (!(piece_locs & (1ULL << (bs.pieces.wking_pos + 7)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.wking_pos, bs.pieces.wking_pos + 7));
                    }
                }
            }

            // Castling
            if (!Check::is_check(bs)) {
                if (bs.caswk && !((piece_locs | enemies) & 96ULL)) {
                    pseudo_legal_moves.push_back(std::pair(4, 6));
                }
                if (bs.caswq && !((piece_locs | enemies) & 12ULL)) {
                    pseudo_legal_moves.push_back(std::pair(4, 2));
                }
            }

            // En Passant
            if (bs.pieces.white_pawns & (1ULL << (bs.ep_targ - 7)) && bs.ep_targ != 47) {
                pseudo_legal_moves.push_back(std::pair(bs.ep_targ - 7, bs.ep_targ));
            }
            if (bs.pieces.white_pawns & (1ULL << (bs.ep_targ - 9)) && bs.ep_targ != 40) {
                pseudo_legal_moves.push_back(std::pair(bs.ep_targ - 9, bs.ep_targ));
            }
        } else {
            piece_locs = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens | (1ULL << bs.pieces.bking_pos);
            enemies = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens | (1ULL << bs.pieces.wking_pos);
            for (int pos = 0; pos < 64; ++pos) {
                if (!(piece_locs & (1ULL << pos))) {
                    continue;
                }
                int file = Helper::file(pos);
                int rank = Helper::rank(pos);
                // Pawns
                if (bs.pieces.black_pawns & (1ULL << pos)) {
                    if (!((piece_locs | enemies) & (1ULL << (pos - 8)))) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 8));
                        if (rank == 1) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 56));
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 120));
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 184));
                        }
                        if (!((piece_locs | enemies) & (1ULL << (pos - 16))) && rank == 6) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 16));
                        }
                    }
                    // Captures
                    if (enemies & (1ULL << (pos - 7)) && file != 7) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 7));
                    }
                    if (enemies & (1ULL << (pos - 9)) && file) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 9));
                    }
                    continue;
                }

                // Knights
                if (bs.pieces.black_knights & (1ULL << pos)) {
                    if (rank < 7 && file < 6) {
                        if (!(piece_locs & (1ULL << (pos + 10)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 10));
                        }
                    }
                    if (rank < 6 && file < 7) {
                        if (!(piece_locs & (1ULL << (pos + 17)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 17));
                        }
                    }
                    if (rank < 6 && file) {
                        if (!(piece_locs & (1ULL << (pos + 15)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 15));
                        }
                    }
                    if (rank < 7 && file > 1) {
                        if (!(piece_locs & (1ULL << (pos + 6)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 6));
                        }
                    }
                    if (rank && file > 1) {
                        if (!(piece_locs & (1ULL << (pos - 10)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 10));
                        }
                    }
                    if (rank > 1 && file) {
                        if (!(piece_locs & (1ULL << (pos - 17)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 17));
                        }
                    }
                    if (rank > 1 && file < 7) {
                        if (!(piece_locs & (1ULL << (pos - 15)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 15));
                        }
                    }
                    if (rank && file < 6) {
                        if (!(piece_locs & (1ULL << (pos - 6)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 6));
                        }
                    }
                    continue;
                }

                // Orthogonal Sliders
                if ((bs.pieces.black_rooks | bs.pieces.black_queens) & (1ULL << pos)) {
                    unsigned long long orthb_mask = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens | (1ULL << bs.pieces.bking_pos);
                    unsigned long long ortha_mask = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens;
                    for (int i = 0; i < file; ++i) {
                        if (orthb_mask & (1ULL << (pos - i - 1))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - i - 1));
                        if (ortha_mask & (1ULL << (pos - i - 1))) {
                            break;
                        }
                    }
                    for (int i = 0; i < 7 - file; ++i) {
                        if (orthb_mask & (1ULL << (pos + i + 1))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + i + 1));
                        if (ortha_mask & (1ULL << (pos + i + 1))) {
                            break;
                        }
                    }
                    for (int j = 0; j < rank; ++j) {
                        if (orthb_mask & (1ULL << (pos - 8 * j - 8))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 8 * j - 8));
                        if (ortha_mask & (1ULL << (pos - 8 * j - 8))) {
                            break;
                        }
                    }
                    for (int j = 0; j < 7 - rank; ++j) {
                        if (orthb_mask & (1ULL << (pos + 8 * j + 8))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 8 * j + 8));
                        if (ortha_mask & (1ULL << (pos + 8 * j + 8))) {
                            break;
                        }
                    }
                }

                // Diagonal Sliders
                if ((bs.pieces.white_bishops | bs.pieces.white_queens) & (1ULL << pos)) {
                    unsigned long long diagb_mask = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens | (1ULL << bs.pieces.bking_pos);
                    unsigned long long diaga_mask = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens;
                    for (int i = 0; i < std::min(rank, file); ++i) {
                        if (diagb_mask & (1ULL << (pos - 9 * i - 9))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 9 * i - 9));
                        if (diaga_mask & (1ULL << (pos - 9 * i - 9))) {
                            break;
                        }
                    }
                    for (int i = 0; i < std::min(7 - rank, 7 - file); ++i) {
                        if (diagb_mask & (1ULL << (pos + 9 * i + 9))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 9 * i + 9));
                        if (diaga_mask & (1ULL << (pos + 9 * i + 9))) {
                            break;
                        }
                    }
                    for (int i = 0; i < std::min(rank, 7 - file); ++i) {
                        if (diagb_mask & (1ULL << (pos - 7 * i - 7))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos - 7 * i - 7));
                        if (diaga_mask & (1ULL << (pos - 7 * i - 7))) {
                            break;
                        }
                    }
                    for (int i = 0; i < std::min(7 - rank, file); ++i) {
                        if (diagb_mask & (1ULL << (pos + 7 * i + 7))) {
                            break;
                        }
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 7 * i + 7));
                        if (diaga_mask & (1ULL << (pos + 7 * i + 7))) {
                            break;
                        }
                    }
                    continue;
                }
            }

            // King
            int kbfile = Helper::file(bs.pieces.bking_pos);
            int kbrank = Helper::rank(bs.pieces.bking_pos);
            if (kbfile) {
                if (!(piece_locs & (1ULL << (bs.pieces.bking_pos - 1)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos - 1));
                }
                if (kbrank) {
                    if (!(piece_locs & (1ULL << (bs.pieces.bking_pos - 9)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos - 9));
                    }
                }
            }
            if (kbrank) {
                if (!(piece_locs & (1ULL << (bs.pieces.bking_pos - 8)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos - 8));
                }
                if (kbfile < 7) {
                    if (!(piece_locs & (1ULL << (bs.pieces.bking_pos - 7)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos - 7));
                    }
                }
            }
            if (kbfile < 7) {
                if (!(piece_locs & (1ULL << (bs.pieces.bking_pos + 1)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos + 1));
                }
                if (kbrank < 7) {
                    if (!(piece_locs & (1ULL << (bs.pieces.bking_pos + 9)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos + 9));
                    }
                }
            }
            if (kbrank < 7) {
                if (!(piece_locs & (1ULL << (bs.pieces.bking_pos + 8)))) {
                    pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos + 8));
                }
                if (kbfile) {
                    if (!(piece_locs & (1ULL << (bs.pieces.bking_pos + 7)))) {
                        pseudo_legal_moves.push_back(std::pair(bs.pieces.bking_pos, bs.pieces.bking_pos + 7));
                    }
                }
            }

            // Castling
            if (!Check::is_check(bs)) {
                if (bs.casbk && !((piece_locs | enemies) & 6917529027641081856ULL)) {
                    pseudo_legal_moves.push_back(std::pair(60, 62));
                }
                if (bs.casbq && !((piece_locs | enemies) & 864691128455135232ULL)) {
                    pseudo_legal_moves.push_back(std::pair(60, 58));
                }
            }

            // En Passant
            if (bs.ep_targ != 64) {
                if (bs.pieces.black_pawns & (1ULL << (bs.ep_targ + 7)) && bs.ep_targ != 16) {
                    pseudo_legal_moves.push_back(std::pair(bs.ep_targ + 7, bs.ep_targ));
                }
                if (bs.pieces.black_pawns & (1ULL << (bs.ep_targ + 9)) && bs.ep_targ != 23) {
                    pseudo_legal_moves.push_back(std::pair(bs.ep_targ + 9, bs.ep_targ));
                }
            }
        }

        std::vector<std::pair<int, int>> legal_moves;
        for (auto& move : pseudo_legal_moves) {
            Board::BoardState b = bs;
            b.update_state(move.first, move.second, 'N');
            b.turn = !b.turn;
            if (!Check::is_check(b)) {
                legal_moves.push_back(move);
            }
        }

        return legal_moves;
    }
} // namespace Move