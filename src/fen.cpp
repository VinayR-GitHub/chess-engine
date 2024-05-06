#include "fen.hpp"

namespace FEN {
    Board::BoardState import_fen(std::string fen1, std::string fen2, std::string fen3, std::string fen4, std::string fen5, std::string fen6) {
        unsigned long long wp = 0LL;
        unsigned long long bp = 0LL;
        unsigned long long wk = 0LL;
        unsigned long long bk = 0LL;
        unsigned long long wb = 0LL;
        unsigned long long bb = 0LL;
        unsigned long long wr = 0LL;
        unsigned long long br = 0LL;
        unsigned long long wq = 0LL;
        unsigned long long bq = 0LL;
        int wking = 0;
        int bking = 0;
        int i = 0, j = 7;
        for (char& c : fen1) {
            int pos = Helper::pos(i, j);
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
                    break;
                case 'P':
                    wp |= (1LL << pos);
                    break;
                case 'N':
                    wk |= (1LL << pos);
                    break;
                case 'B':
                    wb |= (1LL << pos);
                    break;
                case 'R':
                    wr |= (1LL << pos);
                    break;
                case 'Q':
                    wq |= (1LL << pos);
                    break;
                case 'K':
                    wking = pos;
                    break;
                case 'p':
                    bp |= (1LL << pos);
                    break;
                case 'n':
                    bk |= (1LL << pos);
                    break;
                case 'b':
                    bb |= (1LL << pos);
                    break;
                case 'r':
                    br |= (1LL << pos);
                    break;
                case 'q':
                    bq |= (1LL << pos);
                    break;
                case 'k':
                    bking = pos;
                    break;
            }
        }
        Board::Bitboard bo = Board::Bitboard(wp, bp, wk, bk, wb, bb, wr, br, wq, bq, wking, bking);

        bool caswk = false;
        bool caswq = false;
        bool casbk = false;
        bool casbq = false;
        if (fen3.find("K") && bo.wking_pos == 4) {
            caswk = true;
        }
        if (fen3.find("Q") && bo.wking_pos == 4) {
            caswq = true;
        }
        if (fen3.find("k") && bo.bking_pos == 60) {
            casbk = true;
        }
        if (fen3.find("q") && bo.bking_pos == 60) {
            casbq = true;
        }

        int ep = 64;
        if (fen4 != "-") {
            ep = Helper::pos(fen4);
        }

        bool t = (fen2 == "w");
        int half = std::stoi(fen5);
        int full = std::stoi(fen6);

        return Board::BoardState(bo, t, ep, caswk, caswq, casbk, casbq, half, full);
    }
    Board::BoardState import_fen(std::string fen) {
        std::string* fenstr = new std::string[6]{};
        for (int i = 0; i < 5; ++i) {
            auto iter = fen.find(" ");
            std::string subfen = fen.substr(0, iter);
            fenstr [i] = subfen;
            fen.erase(0, iter);
        }
        fenstr [5] = fen;
        import_fen(fenstr [0], fenstr [1], fenstr [2], fenstr [3], fenstr [4], fenstr [5]);
    }
}