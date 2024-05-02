#ifndef FEN_HPP_
#define FEN_HPP_

#include "helper.hpp"
#include "bitboards.hpp"
#include <string>
#include <array>

namespace FEN {
    Board::BoardState import_fen(std::string fen1, std::string fen2, std::string fen3, std::string fen4, std::string fen5, std::string fen6);
    Board::BoardState import_fen(std::string fen);
    std::string export_fen(Board::BoardState bs);
} // namespace FEN

#endif // #ifndef FEN_HPP_