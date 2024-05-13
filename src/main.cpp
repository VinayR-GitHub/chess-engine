#include "helper.hpp"
#include "board.hpp"
#include "fen.hpp"
#include "movegen.hpp"
#include "gameend.hpp"
#include "search.hpp"
#include <iostream>
#include <array>
#include <stdlib.h>
#include <climits>

int main(int argc, char* argv[]) {
    std::string input;
    while (true) {
        std::cin >> input;
        if (input == "ocp") {
            std::cout << "ocpok\n";
            break;
        }
    }

    /** STAGES:
     * 0 - board initialisation.
     * 1 - colour initialisation.
     * 2 - position start command.
     * 3 - open for game commands.
     */
    int stage = 0;
    bool col;
    bool updated;
    Board::BoardState cur_state;

    BOARDINIT:
        while (true) {
            std::cin >> input;
            if (input == "quit") {
                std::cout << "quitok\n";
                exit(EXIT_SUCCESS);
            }
            if (input == "hold") {
                std::cout << "holdok\n";
                goto HOLD;
            }
            if (input == "boardinit[]") {
                cur_state = Board::BoardState();
                std::cout << "boardok\n";
                ++stage;
                break;
            }
            if (input == "boardinit") {
                std::string* fenstr = new std::string[6]{};
                std::cin >> input;
                fenstr [0] = input;
                std::cin >> input;
                fenstr [1] = input;
                std::cin >> input;
                fenstr [2] = input;
                std::cin >> input;
                fenstr [3] = input;
                std::cin >> input;
                fenstr [4] = input;
                std::cin >> input;
                fenstr [5] = input;
                cur_state = FEN::import_fen(fenstr [0], fenstr [1], fenstr [2], fenstr [3], fenstr [4], fenstr [5]);
                std::cout << "boardok\n";
                ++stage;
                break;
            }
        }

    COLINIT:
        while (true) {
            std::cin >> input;
            if (input == "quit") {
                std::cout << "quitok\n";
                exit(EXIT_SUCCESS);
            }
            if (input == "hold") {
                std::cout << "holdok\n";
                goto HOLD;
            }
            if (input == "assign") {
                std::cin >> input;
                col = input == "W";
                std::cout << "assignok\n";
                ++stage;
                break;
            }
        }
        updated = col == cur_state.turn;

    BEGINGAME:
        while (true) {
            std::cin >> input;
            if (input == "quit") {
                std::cout << "quitok\n";
                exit(EXIT_SUCCESS);
            }
            if (input == "hold") {
                std::cout << "holdok\n";
                goto HOLD;
            }
            if (input == "startpos") {
                std::cout << "started\n";
                ++stage;
                break;
            }
        }

    OPEN:
        if (updated) {
            while (true) {
                std::cin >> input;
                if (input == "quit") {
                    std::cout << "quitok\n";
                    exit(EXIT_SUCCESS);
                }
                if (input == "hold") {
                    std::cout << "holdok\n";
                    goto HOLD;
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
                            break;
                        case 1:
                            std::cout << "overyes W CHECKMATE\n";
                            break;
                        case -1:
                            std::cout << "overyes B CHECKMATE\n";
                    }
                } else if (input == "whateval") {
                    int eval = Eval::total_millipawn(cur_state);
                    switch (eval) {
                        case INT_MAX:
                            std::cout << "overyes W CHECKMATE\n";
                            break;
                        case INT_MIN:
                            std::cout << "overyes B CHECKMATE\n";
                            break;
                        default:
                            std::cout << "eval " << eval << '\n';
                    }
                } else if (input == "whatevalmm") {
                    int depth;
                    std::cin >> depth;
                    int eval = Search::Minimax::find_optimal_evaluation(cur_state, depth, INT_MIN, INT_MAX);
                    switch (eval) {
                        case INT_MAX:
                            std::cout << "evalmm whitewin\n";
                            break;
                        case INT_MIN:
                            std::cout << "evalmm blackwin\n";
                            break;
                        default:
                            std::cout << "evalmm " << eval << '\n';
                    }
                } else if (input == "ponder") {
                    std::cin >> input;
                    int depth;
                    try {
                        depth = std::stoi(input);
                    } catch(const std::exception& e) {
                        depth = 4;
                    }
                    std::cout << "ponderstart\n";
                    std::pair<int, int> optimal_move = Search::Minimax::pick_best_move(cur_state, depth, INT_MIN, INT_MAX);
                    std::cout << "bestmove " << Helper::coord(optimal_move.first) << ' ' << Helper::coord(optimal_move.second & 0b111111) << ' ' << Helper::promotion_piece(optimal_move.second) << '\n';
                    cur_state.update_state(optimal_move.first, optimal_move.second & 0b111111, Helper::promotion_piece(optimal_move.second));
                    updated = false;
                    goto OPEN;
                }
            }
        } else {
            while (true) {
                std::cin >> input;
                if (input == "quit") {
                    std::cout << "quitok\n";
                    exit(EXIT_SUCCESS);
                }
                if (input == "hold") {
                    std::cout << "holdok\n";
                    goto HOLD;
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
                            break;
                        case 1:
                            std::cout << "overyes W CHECKMATE\n";
                            break;
                        case -1:
                            std::cout << "overyes B CHECKMATE\n";
                    }
                } else if (input == "whateval") {
                    int eval = Eval::total_millipawn(cur_state);
                    switch (eval) {
                        case INT_MAX:
                            std::cout << "overyes W CHECKMATE\n";
                            break;
                        case INT_MIN:
                            std::cout << "overyes B CHECKMATE\n";
                            break;
                        default:
                            std::cout << "eval " << eval << '\n';
                    }
                } else if (input == "whatevalmm") {
                    int depth;
                    std::cin >> depth;
                    int eval = Search::Minimax::find_optimal_evaluation(cur_state, depth, INT_MIN, INT_MAX);
                    switch (eval) {
                        case INT_MAX:
                            std::cout << "evalmm whitewin\n";
                            break;
                        case INT_MIN:
                            std::cout << "evalmm blackwin\n";
                            break;
                        default:
                            std::cout << "evalmm " << eval << '\n';
                    }
                } else if (input == "update") {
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
                    updated = true;
                    goto OPEN;
                }
            }
        }
    
    HOLD:
        while (true) {
            std::cin >> input;
            if (input == "quit") {
                std::cout << "quitok\n";
                exit(EXIT_SUCCESS);
            }
            if (input == "open") {
                std::cout << "openok\n";
                switch (stage) {
                    case 0:
                        goto BOARDINIT;
                    case 1:
                        goto COLINIT;
                    case 2:
                        goto BEGINGAME;
                    case 3:
                        goto OPEN;
                }
            }
        }

    return 0;
}