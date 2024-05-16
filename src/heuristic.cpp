#include "heuristic.hpp"

namespace Heuristic {
    namespace Ordering {
        bool better_move(std::pair<int, int> movea, std::pair<int, int> moveb, Board::BoardState bs) {
            int aval = 0;
            int bval = 0;
            unsigned long long opps;

            // Move A
            if (bs.turn) {
                opps = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens;
                if (opps & (1ULL << movea.second)) {
                    if (bs.pieces.black_pawns & (1ULL << movea.second)) {
                        aval += 1000;
                        aval += Eval::Bpawn_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else if (bs.pieces.black_knights & (1ULL << movea.second)) {
                        aval += 3000;
                        aval += Eval::Bknight_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else if (bs.pieces.black_bishops & (1ULL << movea.second)) {
                        aval += 3100;
                        aval += Eval::Bbishop_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else if (bs.pieces.black_rooks & (1ULL << movea.second)) {
                        aval += 4900;
                        aval += Eval::Brook_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else {
                        aval += 9500;
                        aval += Eval::Bqueen_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    }
                }
                if (bs.pieces.white_pawns & (1ULL << movea.first)) {
                    aval += Eval::Wpawn_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Wpawn_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.white_knights & (1ULL << movea.first)) {
                    aval += Eval::Wknight_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Wknight_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.white_bishops & (1ULL << movea.first)) {
                    aval += Eval::Wbishop_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Wbishop_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.white_rooks & (1ULL << movea.first)) {
                    aval += Eval::Wrook_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Wrook_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.white_queens & (1ULL << movea.first)) {
                    aval += Eval::Wqueen_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Wqueen_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } // Ignore king adjustments.
            } else {
                opps = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens;
                if (opps & (1ULL << movea.second)) {
                    if (bs.pieces.white_pawns & (1ULL << movea.second)) {
                        aval += 1000;
                        aval += Eval::Wpawn_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else if (bs.pieces.white_knights & (1ULL << movea.second)) {
                        aval += 3000;
                        aval += Eval::Wknight_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else if (bs.pieces.white_bishops & (1ULL << movea.second)) {
                        aval += 3100;
                        aval += Eval::Wbishop_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else if (bs.pieces.white_rooks & (1ULL << movea.second)) {
                        aval += 4900;
                        aval += Eval::Wrook_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    } else {
                        aval += 9500;
                        aval += Eval::Wqueen_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    }
                }
                if (bs.pieces.black_pawns & (1ULL << movea.first)) {
                    aval += Eval::Bpawn_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Bpawn_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.black_knights & (1ULL << movea.first)) {
                    aval += Eval::Bknight_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Bknight_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.black_bishops & (1ULL << movea.first)) {
                    aval += Eval::Bbishop_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Bbishop_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.black_rooks & (1ULL << movea.first)) {
                    aval += Eval::Brook_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Brook_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } else if (bs.pieces.black_queens & (1ULL << movea.first)) {
                    aval += Eval::Bqueen_table [7 - Helper::rank(movea.second)][Helper::file(movea.second)];
                    aval -= Eval::Bqueen_table [7 - Helper::rank(movea.first)][Helper::file(movea.first)];
                } // Ignore king adjustments.
            }

            // Move B
            if (bs.turn) {
                opps = bs.pieces.black_pawns | bs.pieces.black_knights | bs.pieces.black_bishops | bs.pieces.black_rooks | bs.pieces.black_queens;
                if (opps & (1ULL << moveb.second)) {
                    if (bs.pieces.black_pawns & (1ULL << moveb.second)) {
                        bval += 1000;
                        bval += Eval::Bpawn_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else if (bs.pieces.black_knights & (1ULL << moveb.second)) {
                        bval += 3000;
                        bval += Eval::Bknight_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else if (bs.pieces.black_bishops & (1ULL << moveb.second)) {
                        bval += 3100;
                        bval += Eval::Bbishop_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else if (bs.pieces.black_rooks & (1ULL << moveb.second)) {
                        bval += 4900;
                        bval += Eval::Brook_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else {
                        bval += 9500;
                        bval += Eval::Bqueen_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    }
                }
                if (bs.pieces.white_pawns & (1ULL << moveb.first)) {
                    bval += Eval::Wpawn_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Wpawn_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.white_knights & (1ULL << moveb.first)) {
                    bval += Eval::Wknight_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Wknight_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.white_bishops & (1ULL << moveb.first)) {
                    bval += Eval::Wbishop_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Wbishop_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.white_rooks & (1ULL << moveb.first)) {
                    bval += Eval::Wrook_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Wrook_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.white_queens & (1ULL << moveb.first)) {
                    bval += Eval::Wqueen_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Wqueen_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } // Ignore king adjustments.
            } else {
                opps = bs.pieces.white_pawns | bs.pieces.white_knights | bs.pieces.white_bishops | bs.pieces.white_rooks | bs.pieces.white_queens;
                if (opps & (1ULL << moveb.second)) {
                    if (bs.pieces.white_pawns & (1ULL << moveb.second)) {
                        bval += 1000;
                        bval += Eval::Wpawn_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else if (bs.pieces.white_knights & (1ULL << moveb.second)) {
                        bval += 3000;
                        bval += Eval::Wknight_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else if (bs.pieces.white_bishops & (1ULL << moveb.second)) {
                        bval += 3100;
                        bval += Eval::Wbishop_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else if (bs.pieces.white_rooks & (1ULL << moveb.second)) {
                        bval += 4900;
                        bval += Eval::Wrook_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    } else {
                        bval += 9500;
                        bval += Eval::Wqueen_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    }
                }
                if (bs.pieces.black_pawns & (1ULL << moveb.first)) {
                    bval += Eval::Bpawn_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Bpawn_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.black_knights & (1ULL << moveb.first)) {
                    bval += Eval::Bknight_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Bknight_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.black_bishops & (1ULL << moveb.first)) {
                    bval += Eval::Bbishop_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Bbishop_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.black_rooks & (1ULL << moveb.first)) {
                    bval += Eval::Brook_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Brook_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } else if (bs.pieces.black_queens & (1ULL << moveb.first)) {
                    bval += Eval::Bqueen_table [7 - Helper::rank(moveb.second)][Helper::file(moveb.second)];
                    bval -= Eval::Bqueen_table [7 - Helper::rank(moveb.first)][Helper::file(moveb.first)];
                } // Ignore king adjustments.
            }

            return (aval > bval);
        }
    } // namespace Ordering
} // namespace Heuristic