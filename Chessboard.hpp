#pragma once

#include "Bitboard.hpp"
#include "Move.hpp"

class Chessboard 
{
    Bitboard bbPiece[13]; //white pawn, black pawn, ... P -> N -> B -> R -> K -> Q
    
    Bitboard whitePieces;
    Bitboard blackPieces;
    Bitboard allPieces;

    uint8_t mailbox[64];

    bool whiteToMove;
    bool possibleEnPassant;
    
    // Initializes an empty board
    void emptyBoard();

    public:

    // makes the ChessBoard into the typical position of a game of chess
    void defaultStartingPosition();

    // prints the current position of the ChessBoard
    void printChessboard();

    // toggles whiteToMove
    void toggleToMove();

    // must be used on an empty square
    void putPiece(int pieceID, int square);

    void removePiece(int square);

    // must be used on an enpty endSquare  
    void movePiece(int startSq, int endSq);

    // responsible for the necessary operations of setting and clearing bitboard bits of relevant squares
    void makeMove(Move m);

    Bitboard getBitboard(int n);
};