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
                    if ((bs.pieces.black_pawns & (1LL << (king_pos + 7)) && Helper::file(king_pos)) || (bs.pieces.black_pawns & (1LL << (king_pos + 9)) && Helper::file(king_pos) != 7)) {
                        return true;
                    }
                }
            } else {
                king_pos = bs.pieces.bking_pos;
                file = Helper::file(king_pos);
                rank = Helper::rank(king_pos);
                if (rank) {
                    if ((bs.pieces.white_pawns & (1LL << (king_pos - 7)) && Helper::file(king_pos) != 7) || (bs.pieces.white_pawns & (1LL << (king_pos - 9)) && Helper::file(king_pos))) {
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
         * When a promotion occurs, the move is legal/non-legal regardless of the piece being promoted to.
         * Hence, the promotion piece IS NOT STORED.
         * The piece can be iterated over during search.
         */

        std::vector<std::pair<int, int>> pseudo_legal_moves;
        unsigned long long piece_locs = (bs.turn) ? bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens | (1LL << bs.pieces.wking_pos) : bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens | (1LL << bs.pieces.bking_pos);
        unsigned long long enemies = (bs.turn) ? bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens | (1LL << bs.pieces.bking_pos) : bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens | (1LL << bs.pieces.wking_pos);
        for (int pos = 0; pos < 64; ++pos) {
            if (!(piece_locs & (1LL << pos))) {
                break;
            }
            int file = Helper::file(pos);
            int rank = Helper::rank(pos);
            if (bs.turn) {
                // Pawns
                if (bs.pieces.white_pawns & (1LL << pos)) {
                    if (!(piece_locs & (1LL << (pos + 8)))) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 8));
                        if (!(piece_locs & (1LL << (pos + 16))) && rank == 1) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 16));
                        }
                    }
                    // Captures
                    if (enemies & (1LL << (pos + 7)) && file) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 7));
                    }
                    if (enemies & (1LL << (pos + 9)) && file != 7) {
                        pseudo_legal_moves.push_back(std::pair(pos, pos + 9));
                    }
                    break;
                }
                // Knights
                if (bs.pieces.white_knights & (1LL << pos)) {
                    if (rank < 7 && file < 6) {
                        if (!(piece_locs & (1LL << (pos + 10)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 10));
                        }
                    }
                    if (rank < 6 && file < 7) {
                        if (!(piece_locs & (1LL << (pos + 17)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 17));
                        }
                    }
                    if (rank < 6 && file) {
                        if (!(piece_locs & (1LL << (pos + 15)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 15));
                        }
                    }
                    if (rank < 7 && file > 1) {
                        if (!(piece_locs & (1LL << (pos + 6)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos + 6));
                        }
                    }
                    if (rank && file > 1) {
                        if (!(piece_locs & (1LL << (pos - 10)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 10));
                        }
                    }
                    if (rank > 1 && file) {
                        if (!(piece_locs & (1LL << (pos - 17)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 17));
                        }
                    }
                    if (rank > 1 && file < 7) {
                        if (!(piece_locs & (1LL << (pos - 15)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 15));
                        }
                    }
                    if (rank && file < 6) {
                        if (!(piece_locs & (1LL << (pos - 6)))) {
                            pseudo_legal_moves.push_back(std::pair(pos, pos - 6));
                        }
                    }
                    break;
                }
                // Orthogonal Sliders
                if ((bs.pieces.white_rooks | bs.pieces.white_queens) & (1LL << pos)) {
                    //
                }
                // Diagonal Sliders
                if ((bs.pieces.white_bishops | bs.pieces.white_queens) & (1LL << pos)) {
                    //
                    break;
                }
                // Kings
                if (pos == bs.pieces.wking_pos) {
                    //
                }
            } else {
                //
            }
        }
        // En Passant
        if (bs.turn) {
            if (bs.pieces.white_pawns & (1LL << (bs.ep_targ - 7)) && bs.ep_targ != 47) {
                pseudo_legal_moves.push_back(std::pair(bs.ep_targ - 7, bs.ep_targ));
            }
            if (bs.pieces.white_pawns & (1LL << (bs.ep_targ - 9)) && bs.ep_targ != 40) {
                pseudo_legal_moves.push_back(std::pair(bs.ep_targ - 9, bs.ep_targ));
            }
        } else {
            //
        }

        std::vector<std::pair<int, int>> legal_moves;
        for (auto& move : pseudo_legal_moves) {
            Board::BoardState b = bs;
            b.update_state(move.first, move.second, 'Q');
            b.turn = !b.turn;
            if (!Check::is_check(b)) {
                legal_moves.push_back(move);
            }
        }

        return legal_moves;
    }
} // namespace Move