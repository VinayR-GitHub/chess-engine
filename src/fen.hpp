#ifndef FEN_HPP_
#define FEN_HPP_

#include "helper.hpp"
#include "board.hpp"
#include <string>
#include <array>

namespace FEN {
    Board::BoardState import_fen(const std::string& fen1, const std::string& fen2, const std::string &fen3, const std::string &fen4, const std::string &fen5, const std::string &fen6);
    Board::BoardState import_fen(std::string fen);
    // std::string export_fen(Board::BoardState bs);
} // namespace FEN

#endif // #ifndef FEN_HPP_