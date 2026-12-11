#pragma once

#include "Bitboard.hpp"
#include "Chessboard.hpp"
#include <array>
#include <bit>

enum class Directions : uint8_t {
    NORTH = 0,
    NORTH_EAST = 1,
    EAST = 2,
    SOUTH_EAST = 3,
    SOUTH = 4,
    SOUTH_WEST = 5,
    WEST = 6,
    NORTH_WEST = 7
};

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

    constexpr std::array<std::array<Bitboard, 64>, 8> fillRays() {
        std::array<std::array<Bitboard, 64>, 8> raysTable {};
        for (int direction = 0; direction < 8; direction++) {
            for (int sq = 0; sq < 64; sq++) {
                Bitboard mySquare = 1ULL << sq;
                Bitboard currentBb = shift[direction](mySquare);
                for (int depth = 0; depth < 6; depth++) {
                    currentBb |= shift[direction](currentBb); 
                }
                raysTable[direction][sq] = currentBb;
            }
        }
        return raysTable;
    }

    // Fill at compile time
    inline constexpr std::array<std::array<Bitboard, 64>, 2> pawnAttacks = fillPawnAttacks(); 
    inline constexpr std::array<Bitboard, 64> knightAttacks = fillKnightAttacks(); 
    inline constexpr std::array<Bitboard, 64> kingAttacks = fillKingAttacks();
    inline constexpr std::array<std::array<Bitboard, 64>, 8> rays = fillRays();


    // Ray depleting functions
    inline Bitboard getBishopsAttacks(Bitboard allPieces, int sq) {
        Bitboard thisBishopAttacks = 0ULL;
        for (int direction = 1; direction < 8; direction += 2) {
            Bitboard thisRay;
            if ((rays[direction][sq] & allPieces) != 0ULL) {
                int blockingSquare;

                // Case where bit weight increases along the ray : both NORTH
                if ((direction == 1) or (direction == 7)) {
                    blockingSquare = std::countr_zero(rays[direction][sq] & allPieces);
                }

                // Case where bit weight decreases along the ray : both SOUTH
                else {
                    blockingSquare = 63 - std::countl_zero(rays[direction][sq] & allPieces);
                }
                thisRay = rays[direction][sq] ^ rays[direction][blockingSquare];
            }

            else {
                thisRay = rays[direction][sq];
            }

            thisBishopAttacks |= thisRay;
        }

        return thisBishopAttacks;
    }

    inline Bitboard getRookAttacks(Bitboard allPieces, int sq) {
        Bitboard thisRookAttacks = 0ULL;
        for (int direction = 0; direction < 8; direction += 2) {
            Bitboard thisRay = 0ULL;
            if ((rays[direction][sq] & allPieces) != 0ULL) {
                int blockingSquare;

                // Case where bit weight increases along the ray : NORTH, EAST
                if (direction < 3) {
                    blockingSquare = std::countr_zero(rays[direction][sq] & allPieces);
                }

                // Case where bit weight decreases along the ray : SOUTH, WEST
                else {
                    blockingSquare = 63 - std::countl_zero(rays[direction][sq] & allPieces);
                }
                thisRay = rays[direction][sq] ^ rays[direction][blockingSquare];
            } else {
                thisRay = rays[direction][sq];
            }
            
            thisRookAttacks |= thisRay;
        }

        return thisRookAttacks;
    }

    inline Bitboard getQueenAttacks(Bitboard allPieces, int sq) {
        return getRookAttacks(allPieces, sq) | getBishopsAttacks(allPieces, sq);
    }
}