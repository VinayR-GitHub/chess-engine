#ifndef MOVEGEN_HPP_
#define MOVEGEN_HPP_

#include "helper.hpp"
#include "board.hpp"
#include <vector>

namespace Move {
    namespace Check {
        bool is_check(const Board::BoardState &bs);
    } // namespace Check
    std::vector<std::pair<int, int>> generate_moves(Board::BoardState bs);
} // namespace Move

#endif // #ifndef MOVEGEN_HPP_