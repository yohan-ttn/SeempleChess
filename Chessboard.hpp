#pragma once

#include "Bitboard.hpp"
#include "Move.hpp"
#include <string>
#include <sstream>
#include <vector>

struct StateInfo
{
    Move m;
    uint8_t castlingRights;
    uint8_t possibleEnPassant;
    uint16_t moveNumber;
    uint8_t halfmoves;
};


class Chessboard 
{
    Bitboard bbPiece[13]; //white pawn, black pawn, ... P -> N -> B -> R -> K -> Q
    
    Bitboard whitePieces;
    Bitboard blackPieces;
    Bitboard allPieces;

    uint8_t mailbox[64];
    uint16_t moveNumber;
    uint8_t halfmoves;

    std::vector<StateInfo> stateStack;

    bool whiteToMove;

    // col : 0-7 is enough to define square (based on whiteToMove), 8 = no en passant available 
    uint8_t possibleEnPassant;

    // KQkq
    uint8_t castlingRights;
    
    // Initializes an empty board
    void emptyBoard();

    // must be used on an empty square
    void putPiece(int pieceID, int square);

    void removePiece(int square);

    // must be used on an enpty endSquare  
    void movePiece(int startSq, int endSq);

    // toggles whiteToMove
    void toggleToMove();

    void updateCastlingRights(int square);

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

    // responsible for the necessary operations of setting and clearing bitboard bits of relevant squares
    bool makeMove(Move m);

    // move is held by stateStack
    void unmakeMove();

    bool isSquareAttacked(int sq);

    bool inCheck();

    void fromFEN(const std::string& FEN);

    // Outputs the FEN of the current position
    std::string toFEN();
};