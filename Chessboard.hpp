#pragma once

#include "Bitboard.hpp"
#include "Move.hpp"
#include <string>
#include <sstream>

class Chessboard 
{
    Bitboard bbPiece[13]; //white pawn, black pawn, ... P -> N -> B -> R -> K -> Q
    
    Bitboard whitePieces;
    Bitboard blackPieces;
    Bitboard allPieces;

    uint8_t mailbox[64];
    uint8_t moveNumber;
    uint8_t halfmoves;


    bool whiteToMove;

    // col : 0-7 is enough to define square (based on whiteToMove), 8 = no en passant available 
    uint8_t possibleEnPassant;

    // KQkq
    uint8_t castlingRights;
    
    // Initializes an empty board
    void emptyBoard();

    public:

    // returns the bitboard of piece n (0-11), or the empty sentinel (12)
    Bitboard getBitboard(int n) const;

    Bitboard getWhitePieces() const;
    Bitboard getBlackPieces() const;
    Bitboard getAllPieces() const;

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

    void updateCastlingRights(int square);

    // responsible for the necessary operations of setting and clearing bitboard bits of relevant squares
    void makeMove(Move m);

    void fromFEN(const std::string& FEN);
};