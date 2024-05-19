#ifndef GAMEEND_HPP_
#define GAMEEND_HPP_

#include "helper.hpp"
#include "board.hpp"
#include "movegen.hpp"
#include <string>

namespace Conclusion {
    std::pair<int, std::string> is_over(const Board::BoardState &bs);
} // namespace Conclusion

#endif // #ifndef GAMEEND_HPP_