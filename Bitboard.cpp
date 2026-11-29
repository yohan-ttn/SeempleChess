#include "Bitboard.hpp"
#include <iostream>

// toggles the status of given square between 0 and 1
U64 Bitboard::swap(int sq) {
    board ^= (1ULL << sq);
    return board;
}

// prints the bitboard as an 8x8 chessboard
void Bitboard::printBitboard() {
    for (int rank = 7; rank >= 0; --rank) {
        std::cout << (rank + 1) << "  ";
        for (int file = 0; file < 8; ++file) {
            int sq = rank * 8 + file;
            std::cout << (is_one(sq) ? "1 " : ". ");
        }
        std::cout << "\n";
    }
    std::cout << "\n   a b c d e f g h\n\n";
}