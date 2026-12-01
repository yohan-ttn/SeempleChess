#include "Chessboard.hpp"

#include <iostream>

// makes the ChessBoard into the typical position of a game of chess
void Chessboard::defaultStartingPosition() {
    //white pawns - black pawns
    pieceType[0] = 0x000000000000FF00ULL;
    pieceType[1] = 0x00FF000000000000ULL;

    // Knights
    pieceType[2] = 0x0000000000000042ULL;
    pieceType[3] = 0x4200000000000000ULL;

    // Bishops
    pieceType[4] = 0x0000000000000024ULL;
    pieceType[5] = 0x2400000000000000ULL;

    // Rooks
    pieceType[6] = 0x0000000000000081ULL;
    pieceType[7] = 0x8100000000000000ULL;

    // Kings
    pieceType[8] = 0x0000000000000010ULL;
    pieceType[9] = 0x1000000000000000ULL;

    // Queens
    pieceType[10] = 0x0000000000000008ULL;
    pieceType[11] = 0x0800000000000000ULL;
}

Bitboard Chessboard::getBitboard(int n) {
    return pieceType[n];
}

// prints the current position of the ChessBoard
void Chessboard::printChessboard() {
    const char pieceSymbols[12] = {
        'P', 'p', // 0, 1: Pawns
        'N', 'n', // 2, 3: Knights
        'B', 'b', // 4, 5: Bishops
        'R', 'r', // 6, 7: Rooks
        'K', 'k', // 8, 9: Kings
        'Q', 'q'  // 10, 11: Queens
    };

    for (int rank = 7; rank >= 0; --rank) {
        std::cout << (rank + 1) << "  ";
        for (int file = 0; file < 8; ++file) {
            int sq = rank * 8 + file;
            char symbol = '.';

            for (int piece = 0; piece < 12; ++piece) {
                if (is_one(pieceType[piece], sq)) {
                    symbol = pieceSymbols[piece];
                    break;
                }
            }

            std::cout << symbol << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n   a b c d e f g h\n\n";
}

void Chessboard::toggleToMove() {
    if (whiteToMove) {
        whiteToMove = false;
    } else {
        whiteToMove = true;
    }
}

void Chessboard::makeMove(Move m) {
    clear(pieceType[startPieceID(m)], startSq(m));
    
    if (endPieceID(m) != 12) {
        clear(pieceType[endPieceID(m)], endSq(m));
    }

    set(pieceType[startPieceID(m)], endSq(m));
    Chessboard::toggleToMove();
}