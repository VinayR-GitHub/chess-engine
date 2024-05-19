#include "fen.hpp"

namespace FEN {
    Board::BoardState import_fen(const std::string& fen1, const std::string& fen2, const std::string &fen3, const std::string &fen4, const std::string &fen5, const std::string &fen6) {
        unsigned long long wp = 0ULL;
        unsigned long long bp = 0ULL;
        unsigned long long wk = 0ULL;
        unsigned long long bk = 0ULL;
        unsigned long long wb = 0ULL;
        unsigned long long bb = 0ULL;
        unsigned long long wr = 0ULL;
        unsigned long long br = 0ULL;
        unsigned long long wq = 0ULL;
        unsigned long long bq = 0ULL;
        int wking = 0;
        int bking = 0;
        int i = 0;
        int j = 7;
        for (const char& c : fen1) {
            const int pos = Helper::pos(i, j);
            switch (c) {
                case '/':
                    i = 0;
                    --j;
                    break;
                case '1':
                    ++i;
                    break;
                case '2':
                    i += 2;
                    break;
                case '3':
                    i += 3;
                    break;
                case '4':
                    i += 4;
                    break;
                case '5':
                    i += 5;
                    break;
                case '6':
                    i += 6;
                    break;
                case '7':
                    i += 7;
                    break;
                case '8':
                    i += 8;
                    break;
                case 'P':
                    wp |= (1ULL << pos);
                    ++i;
                    break;
                case 'N':
                    wk |= (1ULL << pos);
                    ++i;
                    break;
                case 'B':
                    wb |= (1ULL << pos);
                    ++i;
                    break;
                case 'R':
                    wr |= (1ULL << pos);
                    ++i;
                    break;
                case 'Q':
                    wq |= (1ULL << pos);
                    ++i;
                    break;
                case 'K':
                    wking = pos;
                    ++i;
                    break;
                case 'p':
                    bp |= (1ULL << pos);
                    ++i;
                    break;
                case 'n':
                    bk |= (1ULL << pos);
                    ++i;
                    break;
                case 'b':
                    bb |= (1ULL << pos);
                    ++i;
                    break;
                case 'r':
                    br |= (1ULL << pos);
                    ++i;
                    break;
                case 'q':
                    bq |= (1ULL << pos);
                    ++i;
                    break;
                default: // case'k'
                    bking = pos;
                    ++i;
                    break;
            }
        }
        const Board::Bitboard bo = Board::Bitboard(wp, bp, wk, bk, wb, bb, wr, br, wq, bq, wking, bking);

        bool caswk = false;
        bool caswq = false;
        bool casbk = false;
        bool casbq = false;
        if (fen3.find('K') && bo.wking_pos == 4) {
            caswk = true;
        }
        if (fen3.find('Q') && bo.wking_pos == 4) {
            caswq = true;
        }
        if (fen3.find('k') && bo.bking_pos == 60) {
            casbk = true;
        }
        if (fen3.find('q') && bo.bking_pos == 60) {
            casbq = true;
        }

        int ep = 64;
        if (fen4 != "-") {
            ep = Helper::pos(fen4);
        }

        const bool t = (fen2 == "w");
        const int half = std::stoi(fen5);
        const int full = std::stoi(fen6);

        return Board::BoardState(bo, t, ep, caswk, caswq, casbk, casbq, half, full);
    }
    Board::BoardState import_fen(std::string fen) {
        std::string* fenstr = new std::string[6]{};
        for (int i = 0; i < 5; ++i) {
            const auto iter = fen.find(' ');
            const std::string subfen = fen.substr(0, iter);
            fenstr [i] = subfen;
            fen.erase(0, iter + 1);
        }
        fenstr [5] = fen;
        const Board::BoardState bs = import_fen(fenstr [0], fenstr [1], fenstr [2], fenstr [3], fenstr [4], fenstr [5]);
        delete(fenstr);

        return bs;
    }
}