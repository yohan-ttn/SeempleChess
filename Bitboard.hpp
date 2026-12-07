#pragma once

#include <iostream>
#include <cstdint>

using Bitboard = uint64_t;

// sets value of given square to 1
inline Bitboard set(Bitboard& bb, int sq) {
    bb |= (1ULL << sq);
    return bb;
}

// sets value of given square to 0 
inline Bitboard clear(Bitboard& bb, int sq) {
    bb &= ~(1ULL << sq);
    return bb;
}
    
// returns true if the square is occupied, false if not
inline bool is_one(Bitboard& bb, int sq) {
    return (bb & (1ULL << sq)) != 0;
}

// toggles the status of given square between 0 and 1
inline Bitboard swap(Bitboard& bb, int sq) {
    bb ^= (1ULL << sq);
    return bb;
}
    
// prints a bitboard as an 8x8 chessboard
inline void printBitboard(Bitboard bb) {
    for (int rank = 7; rank >= 0; --rank) {
        std::cout << (rank + 1) << "  ";
        for (int file = 0; file < 8; ++file) {
            int sq = rank * 8 + file;
            std::cout << (is_one(bb, sq) ? "1 " : ". ");
        }
        std::cout << "\n";
    }
    std::cout << "\n   a b c d e f g h\n\n";
}