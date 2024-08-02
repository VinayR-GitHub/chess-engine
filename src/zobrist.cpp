#include "zobrist.hpp"

namespace Hash {
    __int128_t* components = new __int128_t[781];

    const __int128_t x0 = 998244353LL;
    const __int128_t m = 233199862320157LL;

    template<class T> T blum_blum_shub(T seed, T mod) {
        seed *= seed;
        seed %= mod;
        return seed;
    }

    void init() {
        __int128_t randnum = x0;
        for (int i = 0; i < 781; ++i) {
            __int128_t num = 0LL;
            for (int j = 0; j < 128; ++j) {
                num += (randnum & 1) << j;
                randnum = blum_blum_shub(randnum, m);
            }
            components [i] = num;
        }
    }

    __int128_t zobrist(Board::BoardState bs) {
        __int128_t hashval = LLONG_MAX;
        for (int i = 0; i < 64; ++i) {
            if (bs.pieces.white_pawns & (1ULL << i)) {
                hashval ^= components [12 * i];
            } else if (bs.pieces.white_knights & (1ULL << i)) {
                hashval ^= components [12 * i + 1];
            } else if (bs.pieces.white_bishops & (1ULL << i)) {
                hashval ^= components [12 * i + 2];
            } else if (bs.pieces.white_rooks & (1ULL << i)) {
                hashval ^= components [12 * i + 3];
            } else if (bs.pieces.white_queens & (1ULL << i)) {
                hashval ^= components [12 * i + 4];
            } else if (bs.pieces.black_pawns & (1ULL << i)) {
                hashval ^= components [12 * i + 5];
            } else if (bs.pieces.black_knights & (1ULL << i)) {
                hashval ^= components [12 * i + 6];
            } else if (bs.pieces.black_bishops & (1ULL << i)) {
                hashval ^= components [12 * i + 7];
            } else if (bs.pieces.black_rooks & (1ULL << i)) {
                hashval ^= components [12 * i + 8];
            } else if (bs.pieces.black_queens & (1ULL << i)) {
                hashval ^= components [12 * i + 9];
            }
        }
        
        hashval ^= components [12 * bs.pieces.wking_pos + 10];
        hashval ^= components [12 * bs.pieces.bking_pos + 11];
        if (bs.caswk) {
            hashval ^= components [768];
        }
        if (bs.caswq) {
            hashval ^= components [769];
        }
        if (bs.casbk) {
            hashval ^= components [770];
        }
        if (bs.casbq) {
            hashval ^= components [771];
        }
        if (bs.ep_targ != 64) {
            hashval ^= components [772 + Helper::file(bs.ep_targ)];
        }
        if (bs.turn) {
            hashval ^= components [780];
        }
        return hashval;
    }
} // namespace Hash