#ifndef HELPER_HPP_
#define HELPER_HPP_

#include <string>

namespace Helper {
    int file(int pos);
    int file(std::string coord);

    int rank(int pos);
    int rank(std::string coord);

    int pos(int file, int rank);
    int pos(std::string coord);
    
    std::string coord(int file, int rank);
    std::string coord(int pos);

    char promotion_piece(int dest);
} // namespace Helper

#endif // #ifndef HELPER_HPP_