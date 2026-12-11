#pragma once

#include <iostream>
#include <cstdint>
#include <array>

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

constexpr int fileOf(int sq) {
    return sq % 8;
}

constexpr int rankOf(int sq) {
    return sq / 8;
}

constexpr int whatSquare(int file, int rank) {
    return rank * 8 + file;
}

// board edges
constexpr Bitboard FILE_A = 0b00000001'00000001'00000001'00000001'00000001'00000001'00000001'00000001;
constexpr Bitboard FILE_H = FILE_A << 7;
constexpr Bitboard RANK_1 = 0b11111111;
constexpr Bitboard RANK_8 = RANK_1 << 56;

// shifts
constexpr Bitboard north(Bitboard bb) {
    return bb << 8;
}

constexpr Bitboard east(Bitboard bb) {
    return (bb & ~FILE_H) << 1;
}

constexpr Bitboard south(Bitboard bb) {
    return bb >> 8;
}

constexpr Bitboard west(Bitboard bb) {
    return (bb & ~FILE_A) >> 1;
}

constexpr Bitboard northEast(Bitboard bb) {
    return north(east(bb));
}

constexpr Bitboard southEast(Bitboard bb) {
    return south(east(bb));
}

constexpr Bitboard southWest(Bitboard bb) {
    return south(west(bb));
}

constexpr Bitboard northWest(Bitboard bb) {
    return north(west(bb));
}

constexpr std::array<Bitboard (*)(Bitboard), 8> shift = {north, northEast, east, southEast, south, southWest, west, northWest};