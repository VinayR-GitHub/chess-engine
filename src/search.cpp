#include "search.hpp"

namespace Search {
    namespace Minimax {
        int find_optimal_evaluation(Board::BoardState bs, int depth, int alpha, int beta) {
            if (!depth) {
                return Eval::total_millipawn(bs);
            }
            std::pair<int, std::string> game_end_state = Conclusion::is_over(bs);
            switch (game_end_state.first) {
                case 0:
                    if (game_end_state.second == "ONGOING") {
                        break;
                    } else {
                        return 0;
                    }
                case 1:
                    return INT_MAX;
                case -1:
                    return INT_MIN;
            }
            std::vector<std::pair<int, int>> moves = Move::generate_moves(bs);
            auto compare = [bs](std::pair<int, int> movea, std::pair<int, int> moveb) {
                return Heuristic::Ordering::better_move(movea, moveb, bs);
            };
            std::sort(moves.begin(), moves.end(), compare); 
            if (bs.turn) {
                int cur = INT_MIN;
                for (auto& move : moves) {
                    Board::BoardState new_state = bs;
                    new_state.update_state(move.first, move.second & 0b111111, Helper::promotion_piece(move.second));
                    int new_eval = find_optimal_evaluation(new_state, depth - 1, alpha, beta);
                    cur = std::max(cur, new_eval);
                    alpha = std::max(alpha, new_eval);
                    if (!(alpha < beta)) {
                        break;
                    }
                }
                return cur;
            } else {
                int cur = INT_MAX;
                for (auto& move : moves) {
                    Board::BoardState new_state = bs;
                    new_state.update_state(move.first, move.second & 0b111111, Helper::promotion_piece(move.second));
                    int new_eval = find_optimal_evaluation(new_state, depth - 1, alpha, beta);
                    cur = std::min(cur, new_eval);
                    beta = std::min(beta, new_eval);
                    if (!(alpha < beta)) {
                        break;
                    }
                }
                return cur;
            }
        }

        std::pair<int, int> pick_best_move(Board::BoardState bs, int depth, int alpha, int beta) {
            /** DEPTH:
             * The depth value must be greater for one to prevent infinite recursion.
             */

            std::vector<std::pair<int, int>> moves = Move::generate_moves(bs);
            auto compare = [bs](std::pair<int, int> movea, std::pair<int, int> moveb) {
                return Heuristic::Ordering::better_move(movea, moveb, bs);
            };
            std::sort(moves.begin(), moves.end(), compare);
            std::pair<int, int> optimal_move = *moves.begin();
            if (bs.turn) {
                int cur = INT_MIN;
                for (auto& move : moves) {
                    Board::BoardState new_state = bs;
                    new_state.update_state(move.first, move.second & 0b111111, Helper::promotion_piece(move.second));
                    int new_eval = find_optimal_evaluation(new_state, depth - 1, alpha, beta);
                    alpha = std::max(alpha, new_eval);
                    if (new_eval > cur) {
                        cur = new_eval;
                        optimal_move = move;
                    }
                }
            } else {
                int cur = INT_MAX;
                for (auto& move : moves) {
                    Board::BoardState new_state = bs;
                    new_state.update_state(move.first, move.second & 0b111111, Helper::promotion_piece(move.second));
                    int new_eval = find_optimal_evaluation(new_state, depth - 1, alpha, beta);
                    beta = std::min(beta, new_eval);
                    if (new_eval < cur) {
                        cur = new_eval;
                        optimal_move = move;
                    }
                }
            }

            return optimal_move;
        }
    } // namespace Minimax
} // namespace Search