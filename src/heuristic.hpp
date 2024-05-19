#ifndef HEURISTIC_HPP_
#define HEURISTIC_HPP_

#include "helper.hpp"
#include "board.hpp"
#include "eval.hpp"

namespace Heuristic::Ordering {
    bool better_move(std::pair<int, int> movea, std::pair<int, int> moveb, Board::BoardState bs);
} // namespace Heuristic::Ordering

#endif // #ifndef HEURISTIC_HPP_