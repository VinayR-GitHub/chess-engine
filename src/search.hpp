#ifndef SEARCH_HPP_
#define SEARCH_HPP_

#include "board.hpp"
#include "movegen.hpp"
#include "gameend.hpp"
#include "eval.hpp"
#include "heuristic.hpp"
#include <vector>
#include <climits>
#include <algorithm>

namespace Search {
    namespace Minimax {
        int find_optimal_evaluation(Board::BoardState bs, int depth, int alpha, int beta);
        std::pair<int, int> pick_best_move(Board::BoardState bs, int depth, int alpha, int beta);
    } // namespace Minimax
} // namespace Search

#endif // #ifndef SEARCH_HPP_