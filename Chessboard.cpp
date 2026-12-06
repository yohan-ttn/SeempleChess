#include "Chessboard.hpp"

#include <iostream>

// makes the ChessBoard into the typical position of a game of chess
void Chessboard::defaultStartingPosition() {
    //white pawns - black pawns
    bbPiece[0] = 0x000000000000FF00ULL;
    bbPiece[1] = 0x00FF000000000000ULL;

    // Knights
    bbPiece[2] = 0x0000000000000042ULL;
    bbPiece[3] = 0x4200000000000000ULL;

    // Bishops
    bbPiece[4] = 0x0000000000000024ULL;
    bbPiece[5] = 0x2400000000000000ULL;

    // Rooks
    bbPiece[6] = 0x0000000000000081ULL;
    bbPiece[7] = 0x8100000000000000ULL;

    // Queens
    bbPiece[8] = 0x0000000000000008ULL;
    bbPiece[9] = 0x0800000000000000ULL;

    // Kings
    bbPiece[10] = 0x0000000000000010ULL;
    bbPiece[11] = 0x1000000000000000ULL;

    // Void array used to catch the clear(empty) scenarios
    bbPiece[12] = 0ULL;

    // Ajouter la mailbox

}

Bitboard Chessboard::getBitboard(int n) {
    return bbPiece[n];
}

// prints the current position of the ChessBoard
void Chessboard::printChessboard() {
    const char pieceSymbols[12] = {
        'P', 'p', // 0, 1: Pawns
        'N', 'n', // 2, 3: Knights
        'B', 'b', // 4, 5: Bishops
        'R', 'r', // 6, 7: Rooks
        'Q', 'q', // 8, 9: Queens
        'K', 'k'  // 10, 11: Kings
    };

    for (int rank = 7; rank >= 0; --rank) {
        std::cout << (rank + 1) << "  ";
        for (int file = 0; file < 8; ++file) {
            int sq = rank * 8 + file;
            char symbol = '.';

            for (int piece = 0; piece < 12; ++piece) {
                if (is_one(bbPiece[piece], sq)) {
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

// must be used on an empty square
void Chessboard::putPiece(int pieceID, int square) {
    set(bbPiece[pieceID], square);
    if (pieceID%2 == 0) {
        set(whitePieces, square);
    } else {
        set(blackPieces, square);
    }
    set(allPieces, square);
    mailbox[square] = pieceID;

}


void Chessboard::removePiece(int square) {
    int pieceID = mailbox[square];
    clear(bbPiece[pieceID], square);
    if (pieceID%2 == 0) {
        clear(whitePieces, square);
    } else {
        clear(blackPieces, square);
    }
    clear(allPieces, square);
    mailbox[square] = 12;
}

// must be used on an empty endSquare
void Chessboard::movePiece(int startSq, int endSq) {
    int pieceID = mailbox[startSq];
    putPiece(pieceID, endSq);
    removePiece(startSq);
}

void Chessboard::makeMove(Move m) {
    // 1. Extract move features
    int startSquare = startSq(m);
    int endSquare = endSq(m);
    int startPiece = startPieceID(m);
    int endPiece = endPieceID(m);
    MoveType type = moveType(m);

    // 2. Common updates (clocks, clearing startSquare / captured endPiece, resetting enPassantSq)
    bbPiece[startPiece] = clear(bbPiece[startPiece], startSquare);

    // 3. Move-type specific logic & placing arriving piece
    switch (type) {
        case MoveType::REGULAR:
            bbPiece[endPiece] = clear(bbPiece[endPiece], endSquare);
            bbPiece[startPiece] = set(bbPiece[startPiece], endSquare);
            break;
        case MoveType::DOUBLE_PAWN_MOVE:
            bbPiece[endPiece] = clear(bbPiece[endPiece], endSquare);
            bbPiece[startPiece] = set(bbPiece[startPiece], endSquare);
            possibleEnPassant = true;
            break;
        case MoveType::KINGSIDE_CASTLING:
            // ...
            break;
        case MoveType::QUEENSIDE_CASTLING:
            // ...
            break;
        case MoveType::EN_PASSANT:
            // ...
            break;
        case MoveType::PROMOTION:
            bbPiece[endPiece] = clear(bbPiece[endPiece], endSquare);
            bbPiece[promotingTo(m)] = set(bbPiece[promotingTo(m)], endSquare);
            break;
    }

    // 4. Castling rights update & toggle side to move

    toggleToMove();
}