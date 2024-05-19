#include "helper.hpp"

namespace Helper {
    int file(const int pos) {
        return pos & 0b111;
    }
    int file(const std::string &coord) {
        return coord [0] - 97;
    }

    int rank(const int pos) {
        return pos >> 3;
    }
    int rank(const std::string &coord) {
        return coord [1] - 49;
    }

    int pos(const int file, const int rank) {
        return (rank << 3) + file;
    }
    int pos(const std::string &coord) {
        return ((coord [1] - 49) << 3) + coord [0] - 97;
    }
    
    std::string coord(const int file, const int rank) {
        std::string res;
        res += static_cast<char>(file + 97);
        res += static_cast<char>(rank + 49);
        return res;
    }
    std::string coord(const int pos) {
        std::string res;
        res += static_cast<char>((pos & 0b111) + 97);
        res += static_cast<char>((pos >> 3) + 49);
        return res;
    }

    char promotion_piece(const int dest) {
        switch (dest / 64) {
            case 0:
                return 'N';
            case 1:
                return 'B';
            case 2:
                return 'R';
            default: // case 3
                return 'Q';
        }
    }
} // namespace Helper