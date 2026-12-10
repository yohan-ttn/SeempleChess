#pragma once

#include "Bitboard.hpp"
#include <array>

namespace Attacks {
    // Pawn attacks
    constexpr std::array<std::array<Bitboard, 64>, 2> fillPawnAttacks() {
        std::array<std::array<Bitboard, 64>, 2> pawnAttacksTable {};
        for (int i = 0; i < 64; i++) {
            Bitboard mySquare = 1ULL << i;
            pawnAttacksTable[0][i] = northEast(mySquare) | northWest(mySquare);
            pawnAttacksTable[1][i] = southEast(mySquare) | southWest(mySquare);
        }
        return pawnAttacksTable;
    }

    // Knight attacks
    constexpr std::array<Bitboard, 64> fillKnightAttacks() {
        std::array<Bitboard, 64> knightAttacksTable {};
        for (int i = 0; i < 64; i++) {
            Bitboard mySquare = 1ULL << i;
            Bitboard N = east(north(north(mySquare))) | west(north(north(mySquare)));
            Bitboard E = north(east(east(mySquare))) | south(east(east(mySquare)));
            Bitboard S = east(south(south(mySquare))) | west(south(south(mySquare)));
            Bitboard W = north(west(west(mySquare))) | south(west(west(mySquare)));
            knightAttacksTable[i] = N | E | S | W;
        }
        return knightAttacksTable;
    }

    // King attacks
    constexpr std::array<Bitboard, 64> fillKingAttacks() {
        std::array<Bitboard, 64> kingAttacksTable {};
        for (int i = 0; i < 64; i++) {
            Bitboard mySquare = 1ULL << i;
            kingAttacksTable[i] = north(mySquare) | northEast(mySquare) | east(mySquare) | southEast(mySquare) | south(mySquare) | southWest(mySquare) | west(mySquare) | northWest(mySquare);
        }
        return kingAttacksTable;
    }

    inline constexpr std::array<std::array<Bitboard, 64>, 2> pawnAttacks = fillPawnAttacks(); 
    inline constexpr std::array<Bitboard, 64> knightAttacks = fillKnightAttacks(); 
    inline constexpr std::array<Bitboard, 64> kingAttacks = fillKingAttacks(); 
}