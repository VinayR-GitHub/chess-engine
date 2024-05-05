#ifndef MOVEGEN_HPP_
#define MOVEGEN_HPP_

#include "helper.hpp"
#include "board.hpp"
#include <vector>

namespace Move {
    namespace Check {
        bool is_check(Board::BoardState bs);
    } // namespace Check
    std::vector<std::pair<int, int>> orth_sliding_moves(Board::BoardState bs);
    std::vector<std::pair<int, int>> diag_sliding_moves(Board::BoardState bs);
    std::vector<std::pair<int, int>> pawn_moves(Board::BoardState bs);
    std::vector<std::pair<int, int>> knight_moves(Board::BoardState bs);
    std::vector<std::pair<int, int>> king_moves(Board::BoardState bs);
} // namespace Move

#endif // #ifndef MOVEGEN_HPP_