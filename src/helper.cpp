#include "helper.hpp"

namespace Helper {
    int file(int pos) {
        return pos & 0b111;
    }
    int file(std::string coord) {
        return coord [0] - 97;
    }

    int rank(int pos) {
        return pos >> 3;
    }
    int rank(std::string coord) {
        return coord [1] - 49;
    }

    int pos(int file, int rank) {
        return rank << 3 + file;
    }
    int pos(std::string coord) {
        return (coord [1] - 49) << 3 + coord [0] - 97;
    }
    
    std::string coord(int file, int rank) {
        std::string res;
        res += (file + 97);
        res += (rank + 49);
        return res;
    }
    std::string coord(int pos) {
        std::string res;
        res += (pos & 0b111 + 97);
        res += (pos >> 3 + 49);
        return res;
    }
} // namespace Helper