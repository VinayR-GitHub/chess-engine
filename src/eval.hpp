#ifndef EVAL_HPP_
#define EVAL_HPP_

#include "bitboards.hpp"

namespace Eval {
    int piece_millipawn(Board::Bitboard bo);
    int activ_millipawn(Board::BoardState bs);
} // namespace Eval

#endif // #ifndef EVAL_HPP_