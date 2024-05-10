#include "helper.hpp"
#include "board.hpp"
#include "fen.hpp"
#include "movegen.hpp"
#include "gameend.hpp"
#include "search.hpp"
#include <iostream>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    std::string input;
    while (true) {
        std::cin >> input;
        if (input == "ocp") {
            std::cout << "ocpok\n";
            break;
        }
    }

    Board::BoardState cur_state;
    while (true) {
        std::cin >> input;
        if (input == "quit") {
            std::cout << "quitok";
            exit(EXIT_SUCCESS);
        }
        if (input == "boardinit[]") {
            cur_state = Board::BoardState();
            std::cout << "boardok\n";
            break;
        } else if (input == "boardinit") {
            std::cin >> input;
            cur_state = FEN::import_fen(input);
            std::cout << "boardok\n";
            break;
        }
    }

    bool col;
    while (true) {
        std::cin >> input;
        if (input == "quit") {
            std::cout << "quitok";
            exit(EXIT_SUCCESS);
        }
        if (input == "assign") {
            std::cin >> input;
            col = input == "W";
            std::cout << "assignok\n";
            break;
        }
    }

    while (true) {
        std::cin >> input;
        if (input == "quit") {
            std::cout << "quitok";
            exit(EXIT_SUCCESS);
        }
        if (input == "startpos") {
            std::cout << "started\n";
            break;
        }
    }

    OPEN:
        if (col) {
            col = false;
            while (true) {
                std::cin >> input;
                if (input == "quit") {
                    std::cout << "quitok";
                    exit(EXIT_SUCCESS);
                }
                if (input == "ponder") {
                    std::cout << "ponderstart\n";
                    std::pair<int, int> optimal_move = Search::Minimax::pick_best_move(cur_state, 4 /* TENTATIVE */);
                    std::cout << "bestmove " << Helper::coord(optimal_move.first) << ' ' << Helper::coord(optimal_move.second & 0b111111) << ' ' << Helper::promotion_piece(optimal_move.second) << '\n';
                    cur_state.update_state(optimal_move.first, optimal_move.second & 0b111111, Helper::promotion_piece(optimal_move.second));
                    while (true) {
                        std::cin >> input;
                        if (input == "quit") {
                            std::cout << "quitok";
                            exit(EXIT_SUCCESS);
                        }
                        if (input == "is_over") {
                            std::pair<int, std::string> conc_data = Conclusion::is_over(cur_state);
                            switch (conc_data.first) {
                                case 0:
                                    if (conc_data.second == "ONGOING") {
                                        std::cout << "overno\n";
                                    } else {
                                        std::cout << "overyes D " << conc_data.second << '\n';
                                    }
                                    goto OPEN;
                                case 1:
                                    std::cout << "overyes W CHECKMATE\n";
                                    goto OPEN;
                                case -1:
                                    std::cout << "overyes B CHECKMATE\n";
                                    goto OPEN;
                            }
                        }
                    }
                }
            }
        }
        while (true) {
            std::cin >> input;
            if (input == "hold") {
                std::cout << "holdok\n";
                goto HOLD;
            }
            if (input == "quit") {
                std::cout << "quitok";
                exit(EXIT_SUCCESS);
            }
            if (input == "update") {
                int origin;
                int destination;
                char promotion;
                std::cin >> input;
                origin = Helper::pos(input);
                std::cin >> input;
                destination = Helper::pos(input);
                std::cin >> input;
                promotion = input [0];
                cur_state.update_state(origin, destination, promotion);
                std::cout << "updateok\n";
                while (true) {
                    std::cin >> input;
                    if (input == "quit") {
                        std::cout << "quitok";
                        exit(EXIT_SUCCESS);
                    }
                    if (input == "ponder") {
                        std::cout << "ponderstart\n";
                        std::pair<int, int> optimal_move = Search::Minimax::pick_best_move(cur_state, 4 /* TENTATIVE */);
                        std::cout << "bestmove " << Helper::coord(optimal_move.first) << ' ' << Helper::coord(optimal_move.second & 0b111111) << ' ' << Helper::promotion_piece(optimal_move.second) << '\n';
                        cur_state.update_state(optimal_move.first, optimal_move.second & 0b111111, Helper::promotion_piece(optimal_move.second));
                        while (true) {
                            std::cin >> input;
                            if (input == "quit") {
                                std::cout << "quitok";
                                exit(EXIT_SUCCESS);
                            }
                            if (input == "is_over") {
                                std::pair<int, std::string> conc_data = Conclusion::is_over(cur_state);
                                switch (conc_data.first) {
                                    case 0:
                                        if (conc_data.second == "ONGOING") {
                                            std::cout << "overno\n";
                                        } else {
                                            std::cout << "overyes D " << conc_data.second << '\n';
                                        }
                                        goto OPEN;
                                    case 1:
                                        std::cout << "overyes W CHECKMATE\n";
                                        goto OPEN;
                                    case -1:
                                        std::cout << "overyes B CHECKMATE\n";
                                        goto OPEN;
                                }
                            }
                        }
                    }
                }
            }
        }
    
    HOLD:
        while (true) {
            std::cin >> input;
            if (input == "open") {
                std::cout << "openok\n";
                goto OPEN;
            }
        }

    return 0;
}