#pragma once

#include <cstdint>

using U64 = uint64_t;

class Bitboard
{
    U64 board;

    public : 

    // constructors
    Bitboard() : board(0ULL) {}
    Bitboard(U64 b) : board(b) {}

    // sets value of given square to 1
    U64 set(int sq) {
        board |= (1ULL << sq);
        return board;
    }

    // sets value of given square to 0 
    U64 clear(int sq) {
        board &= ~(1ULL << sq);
        return board;
    }
    
    // returns true if the square is occupied, false if not
    bool is_one(int sq) const {
        return (board & (1ULL << sq)) != 0;
    }

    // toggles the status of given square between 0 and 1
    U64 swap(int sq);
    
    // prints a bitboard as an 8x8 chessboard
    void printBitboard();
};