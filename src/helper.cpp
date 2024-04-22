#include "helper.hpp"

namespace Helper {
    int file(int pos) {
        return pos & 0b111;
    }

    int rank(int pos) {
        return pos >> 3;
    }
    
    int pos(int file, int rank) {
        return rank << 3 + file;
    }
} // namespace Helper